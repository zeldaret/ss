#include "d/d_dylink.h"

#include "DynamicLink.h"
#include "common.h"
#include "m/m_dvd.h"
#include "m/m_heap.h"
#include "s/s_Print.h"
#include "string.h"

#include "rvl/DVD.h"  // IWYU pragma: export
#include "rvl/NAND.h" // IWYU pragma: export

namespace dDyl {

// from NSMBW
struct DynamicName_t {
    u16 relId;
    const char *name;
};

} // namespace dDyl

// from NSMBW
extern const dDyl::DynamicName_t DynamicNameTable[];

static const dDyl::DynamicName_t *pDynamicNameTable;
static int nDynamicNameTable;

// from NSMBW
DynamicModuleControl s_ProfileDMC("d_profile", nullptr);

namespace DynamicModuleCallback {
void *InitCallback(void *arg);
}

namespace dDyl {

DynamicModuleControl **pDMC;
int nDMC;
EGG::Heap *cCc_frmHeap;
u32 Initialized;
mDvd_callback_c *DVD;

enum NandChunkStatus {
    Success = 1,
    DVDPending = 2,
    NANDPending = 4,
    Error = 8,

    FinalizedMask = Success | Error,
};

NandChunkStatus status_1 = Success;
NandChunkStatus status_2 = Success;
char relsDir[] = "/rels";

// from NSMBW
int cCc_Init(int maxRelId, const DynamicName_t *dynNameTable, int dynNameTableNum, EGG::Heap *parentHeap) {
    cCc_frmHeap = mHeap::createFrmHeap(
        maxRelId * 0x10 + dynNameTableNum * 0x48, parentHeap, "ダイナミックリンク制御用ヒープ(dDyl::cCc_frmHeap)", 0x20,
        mHeap::OPT_NONE
    );

    mHeap _guard(cCc_frmHeap);

    nDMC = maxRelId;
    pDMC = new DynamicModuleControl *[maxRelId]();
    memset(pDMC, 0, sizeof(void *) * nDMC);

    pDynamicNameTable = dynNameTable;
    nDynamicNameTable = dynNameTableNum;

    for (int i = 0; i < nDynamicNameTable; i++) {
        const DynamicName_t *rel = &pDynamicNameTable[i];
        if (rel->name != nullptr) {
            for (int j = 0; j < nDMC; j++) {
                DynamicModuleControl **dmc = &pDMC[j];
                if (*dmc != nullptr) {
                    const char *nm = (*dmc)->getModuleName();
                    if (!strcmp(rel->name, nm)) {
                        pDMC[rel->relId] = pDMC[j];
                        break;
                    }
                }
            }
            if (pDMC[rel->relId] == nullptr) {
                pDMC[rel->relId] = new DynamicModuleControl(rel->name, nullptr);
            }
        }
    }
    cCc_frmHeap->adjust();
    return 1;
}

bool isLinked(u16 relId) {
    return pDMC[relId] != nullptr ? pDMC[relId]->isLinked() : true;
}

BOOL Unlink(u16 relId) {
    DynamicModuleControl *dmc = pDMC[relId];
    if (dmc != nullptr) {
        return dmc->unlink();
    }

    return false;
}

// from NSMBW
int LinkASync(u16 relId) {
    if (!Initialized) {
        return 0;
    }

    DynamicModuleControl *dmc = pDMC[relId];
    if (dmc != nullptr) {
        if (dmc->load_async()) {
            return dmc->link() ? 1 : 2;
        } else {
            return 0;
        }
    } else {
        return 1;
    }
}

struct UnkNandQueue {
    UnkNandQueue() {
        OSInitThreadQueue(&queue);
    }
    ~UnkNandQueue() {}

    void sleep() {
        OSSleepThread(&queue);
    }

    void wakeup() {
        OSWakeupThread(&queue);
    }

    /* 0x00 */ OSThreadQueue queue;
};

struct UnkNandStruct {
    /* 0x00 */ volatile NandChunkStatus status; // set by the callbacks
    /* 0x04 */ UnkNandQueue queue;
    /* 0x0C */ DVDFileInfo dvdFileInfo;
    /* 0x48 */ NANDFileInfo *nandFileInfo;
    /* 0x4C */ NANDCommandBlock nandBlock;

    UnkNandStruct() : status(status_2), nandFileInfo(nullptr) {
        updateStatus(status_1);
        nandFileInfo = nullptr;
        dvdFileInfo.block.userData = this;
        NANDSetUserData(&nandBlock, this);
    }

    ~UnkNandStruct() {
        waitForFinalization();
    }

    void waitForFinalization() {
        if (!isFinalized()) {
            BOOL enabled = OSDisableInterrupts();
            while (!isFinalized()) {
                queue.sleep();
            }
            OSRestoreInterrupts(enabled);
        }
    }

    BOOL isFinalized() {
        return status & FinalizedMask;
    }

    void updateStatus(NandChunkStatus newStatus) {
        if (status != newStatus) {
            status = newStatus;
            queue.wakeup();
        }
    }

    void open(s32 entryNum, NANDFileInfo *fInfo) {
        DVDFastOpen(entryNum, &dvdFileInfo);
        nandFileInfo = fInfo;
    }

    BOOL isError() {
        return status & Error;
    }
};

void nandCallback(s32 result, NANDCommandBlock *block) {
    UnkNandStruct *s = reinterpret_cast<UnkNandStruct *>(NANDGetUserData(block));
    NandChunkStatus status = result >= 0 ? Success : Error;
    s->updateStatus(status);
}

void dvdCallback(s32 result, DVDFileInfo *dvdInfo) {
    NandChunkStatus status = Error;
    UnkNandStruct *s = reinterpret_cast<UnkNandStruct *>(dvdInfo->block.userData);
    u32 length = dvdInfo->block.length;
    if (result == length) {
        if (!NANDWriteAsync(s->nandFileInfo, dvdInfo->block.addr, length, nandCallback, &s->nandBlock)) {
            status = NANDPending;
        }
    }
    s->updateStatus(status);
}

bool startDvdRead(UnkNandStruct *s, void *dst, s32 size, s32 offset) {
    s->waitForFinalization();

    if (s->isError()) {
        return false;
    }

    BOOL dvdResult = DVDReadAsyncPrio(&s->dvdFileInfo, dst, size, offset, dvdCallback, 2);
    NandChunkStatus status = dvdResult != 0 ? DVDPending : Error;
    s->updateStatus(status);
    return dvdResult;
}

static const int BUFFER_SIZE = 0x80000;

bool copyRelFromDvdToNand(char *relPath, char *tmpRelPath, EGG::Heap *heap) {
    DVDFileInfo dvdFileInfo;
    NANDFileInfo nandFileInfo;

    s32 entryNum = DVDConvertPathToEntrynum(relPath);
    if (entryNum >= 0 && DVDFastOpen(entryNum, &dvdFileInfo)) {
        u32 sizeRead = 0;
        u32 fileSize = ROUND_UP(dvdFileInfo.size, 0x20);
        NANDResult deleteResult = NANDDelete(tmpRelPath);
        if ((deleteResult == NAND_RESULT_OK || deleteResult == NAND_RESULT_NOEXISTS) &&
            NANDCreate(tmpRelPath, NAND_PERM_RUSR | NAND_PERM_WUSR, 0) == NAND_RESULT_OK &&
            NANDOpen(tmpRelPath, &nandFileInfo, 2) == NAND_RESULT_OK) {
            sLib::printf("BufferSize %u KB\n", BUFFER_SIZE / 0x400);

            void *buf = heap->alloc(BUFFER_SIZE, 0x20);
            if (buf != nullptr) {
                {
                    int chunkSize = BUFFER_SIZE;
                    chunkSize /= 2;
                    UnkNandStruct nandStructs[2];

                    nandStructs[0].open(entryNum, &nandFileInfo);
                    nandStructs[1].open(entryNum, &nandFileInfo);

                    // dispatch multiple requests to load parts of the profile REL in parallel
                    int whichThread = 0;
                    for (; sizeRead < fileSize; sizeRead += chunkSize) {
                        if (chunkSize > fileSize - sizeRead) {
                            chunkSize = fileSize - sizeRead;
                        }
                        if (!startDvdRead(
                                &nandStructs[whichThread], ((u8 *)buf) + whichThread * BUFFER_SIZE / 2, chunkSize,
                                /* offset */ sizeRead
                            )) {
                            break;
                        }

                        whichThread ^= 1;
                    }

                    nandStructs[0].waitForFinalization();
                    nandStructs[1].waitForFinalization();

                    if (nandStructs[0].isError() || nandStructs[1].isError()) {
                        sizeRead = 0;
                    }
                }

                heap->free(buf);
            }

            if (NANDClose(&nandFileInfo) != NAND_RESULT_OK) {
                sizeRead = 0;
            }
        }

        DVDClose(&dvdFileInfo);
        return sizeRead >= fileSize;
    }
    return false;
}

void *loadRelsArcCallback(void *arg) {
    EGG::Archive *arc = nullptr;
    EGG::Heap *heap = DynamicModuleControl::sDylinkHeap;

    char rels[] = "/rels.arc";
    char tmpRels[] = "/tmp/rels.arc";

    if (copyRelFromDvdToNand(rels, tmpRels, heap)) {
        arc = EGG::Archive::loadFST(tmpRels, heap, 0x20);
    }
    if (arc != nullptr) {
        DynamicModuleControl::sArchive = arc;
    }
    return reinterpret_cast<void *>(arc);
}

} // namespace dDyl

// from NSMBW
void *DynamicModuleCallback::InitCallback(void *arg) {
    DynamicModuleControl::initialize(mHeap::g_dylinkHeap);
    DynamicModuleControl::sRelsDir = dDyl::relsDir;
    DVDFileInfo info;

    if (DVDOpen("/RVZELDANP.str", &info)) {
        if (info.size != 0) {
            u32 size = ROUND_UP(info.size, 0x20);
            void *destination = DynamicModuleControl::sDylinkHeap->alloc(size, 0x20);
            DVDReadPrio(&info, destination, size, 0, 2);
            OSSetStringTable(destination);
        }
        DVDClose(&info);
    }

    BOOL result = s_ProfileDMC.link();
    do {
    } while (!result);
    dDyl::Initialized = 1;
    return reinterpret_cast<void *>(true);
}

namespace dDyl {

void InitAsync() {
    cCc_Init(0x2bf, DynamicNameTable, 0x27c, mHeap::g_dylinkHeap);
    DVD = mDvd_callback_c::createOrDie(DynamicModuleCallback::InitCallback, mHeap::g_dylinkHeap);
}

bool InitAsyncIsDone() {
    if (DVD == nullptr) {
        return true;
    }

    if (DVD->isDone()) {
        DVD->destroy();
        DVD = nullptr;
        return true;
    }

    return false;
}

void initRelsArc() {
    DVD = mDvd_callback_c::createOrDie(loadRelsArcCallback, nullptr);
}

} // namespace dDyl

dDynamicModuleControl::~dDynamicModuleControl() {
    if (mPtr != nullptr) {
        do_unlink();
    }
}

void dDynamicModuleControl::set(u16 *ptr, int count) {
    mPtr = ptr;
    mCount = count;
}

BOOL dDynamicModuleControl::do_link() const {
    if (mPtr == nullptr) {
        return true;
    }
    bool result = true;
    u16 *rel = mPtr;
    for (int i = 0; i < mCount; i++) {
        bool linked = dDyl::isLinked(*rel);
        if (!linked && dDyl::LinkASync(*rel) != 1) {
            result = false;
            break;
        }
        rel++;
    }
    return result;
}

BOOL dDynamicModuleControl::do_unlink() {
    u16 *rel = mPtr;
    if (rel == nullptr) {
        return true;
    }
    for (int i = 0; i < mCount; i++) {
        bool linked = dDyl::isLinked(*rel);
        if (linked && dDyl::Unlink(*rel) == 0) {
            return false;
        }
        rel++;
    }
    mPtr = nullptr;
    return true;
}
