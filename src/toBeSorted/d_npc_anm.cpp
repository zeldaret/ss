#include "toBeSorted/d_npc_anm.h"

#include "c/c_math.h"
#include "nw4r/g3d/g3d_anmchr.h"
#include "s/s_Math.h"
#include "sized_string.h"
#include "toBeSorted/arc_managers/oarc_manager.h"

#include "rvl/VI.h"

// Disable/enable the procedural eye movement. Not decompiled yet, part of d_a_npc.cpp
extern "C" void fn_8003AFF0(void *, void *);
extern "C" void fn_8003B010(void *, void *);

// The chance is clamped to 1, so single and double blinks simply alternate
const dNpcBlink_c::Param dNpcFaceMotionPlayer_c::sBlinkParam = {0, 120, 180.0f};

bool dNpcBlink_c::start(m3d::anmTexPat_c *anmTexPat) {
    mpAnmTexPat = anmTexPat;
    setNextBlink();
    return true;
}

void dNpcBlink_c::calc() {
    if (isActive()) {
        if (mTimer > 0) {
            if (sLib::calcTimer(&mTimer) == 0) {
                mNumBlinks = mNextNumBlinks;
            }
        } else {
            mpAnmTexPat->play();
            if (mpAnmTexPat->isStop(0)) {
                mpAnmTexPat->setFrame(0.0f, 0);
                if (sLib::calcTimer(&mNumBlinks) == 0) {
                    setNextBlink();
                }
            }
        }
    }
}

void dNpcBlink_c::setNextBlink() {
    mTimer = cM::rndRange<int>(mParam.mMinInterval, mParam.mMinInterval + mParam.mIntervalRange);
    if (isDoubleBlink()) {
        mNextNumBlinks = 2;
    } else {
        mNextNumBlinks = 1;
    }
}

bool dNpcBlink_c::isDoubleBlink() {
    // Never blink twice two times in a row
    if (mNextNumBlinks == 0 || mNextNumBlinks == 2) {
        return false;
    }
    return cM::rnd() < mParam.mDoubleBlinkChance;
}

void dNpcAnmMdlCallback_c::ExecCallbackA(
    nw4r::g3d::ChrAnmResult *result, nw4r::g3d::ResMdl mdl, nw4r::g3d::FuncObjCalcWorld *funcObj
) {
    u16 nodeId = funcObj->GetCallbackNodeID();
    if (mpNodeTypes == nullptr || (mBlendNodeTypes & mpNodeTypes[nodeId])) {
        m3d::mdl_c::mdlCallback_c::ExecCallbackA(result, mdl, funcObj);
    } else {
        nw4r::g3d::ChrAnmResult *nodeResult = getNodeResult(nodeId);
        *nodeResult = *result;
        nodeResult->flags = 1;
        if (mpBaseCallback != nullptr) {
            mpBaseCallback->timingA(nodeId, result, mdl);
        }
    }
}

inline dNpcBlink_c::dNpcBlink_c(const Param &param)
    : mpAnmTexPat(nullptr), mTimer(0), mNextNumBlinks(0), mParam(param) {
    mParam.mDoubleBlinkChance = cM::minMaxLimit(param.mDoubleBlinkChance, 0.0f, 1.0f);
}

// Not in the final binary, but something here must have used dNpcBlink_c for its destructor to be emitted at this point
static void unusedBlink(const dNpcBlink_c::Param &param) {
    dNpcBlink_c blink(param);
}

dNpcAnmChrPair_c::dNpcAnmChrPair_c(m3d::anmChr_c *anm0, m3d::anmChr_c *anm1) {
    mpAnms[0] = anm0;
    mpAnms[1] = anm1;
    mBlendTimer = 0.0f;
    mBlendFrames = 0.0f;
    mCurrentIdx = 0;
}

bool dNpcAnmChrPair_c::setAnm(m3d::bmdl_c &mdl, nw4r::g3d::ResAnmChr anm, m3d::playMode_e mode, f32 blendFrames) {
    setBlendFrames(blendFrames);
    mCurrentIdx ^= 1;
    if (mpAnms[mCurrentIdx] != nullptr) {
        mpAnms[mCurrentIdx]->setAnm(mdl, anm, mode);
    }
    return true;
}

void dNpcAnmChrPair_c::calcWeight(m3d::anmChrBlend_c *blend, s32 firstIdx) {
    if (isBlending()) {
        f32 prevWeight = 0.0f;
        if (mBlendTimer > 0.0f) {
            prevWeight = mBlendTimer / mBlendFrames;
            mBlendTimer -= 1.0f;
        } else {
            mBlendTimer = 0.0f;
            mBlendFrames = 0.0f;
        }
        s32 currentIdx = firstIdx + getCurrentIdx();
        s32 prevIdx = firstIdx + getPrevIdx();
        blend->setWeight(currentIdx, 1.0f - prevWeight);
        blend->setWeight(prevIdx, prevWeight);
    }
}

void dNpcAnmChrPair_c::setBlendFrames(f32 blendFrames) {
    mBlendTimer = mBlendFrames = blendFrames;
}

m3d::anmChr_c *dNpcAnmChrPair_c::getCurrentAnm() const {
    return mpAnms[mCurrentIdx];
}

m3d::anmChr_c *dNpcAnmChrPair_c::getPrevAnm() const {
    return mpAnms[mCurrentIdx ^ 1];
}

s32 dNpcAnmChrPair_c::getCurrentIdx() const {
    return mCurrentIdx;
}

s32 dNpcAnmChrPair_c::getPrevIdx() const {
    return mCurrentIdx ^ 1;
}

void dNpcAnmChrPair_c::play() {
    if (isBlending() && mpAnms[mCurrentIdx ^ 1] != nullptr) {
        mpAnms[mCurrentIdx ^ 1]->play();
    }
    if (mpAnms[mCurrentIdx] != nullptr) {
        mpAnms[mCurrentIdx]->play();
    }
}

bool dNpcAnmChrPair_c::isBlending() const {
    return mBlendFrames > 0.0f;
}

dNpcMotionPlayer_c::dNpcMotionPlayer_c(const dNpcMotionSeqList_c *seqList) : mpSeqList(seqList), mBlendEnabled(false) {
    reset();
}

const dNpcMotionStep_c *dNpcMotionPlayer_c::getStep(s32 step) const {
    return getSeq(mSeqNo) != nullptr ? &getSeq(mSeqNo)->mpSteps[step] : nullptr;
}

bool dNpcMotionPlayer_c::enableBlend() {
    mBlendEnabled = getAnmChrPair() != nullptr;
    return mBlendEnabled;
}

dNpcAnmChrPair_c *dNpcMotionPlayer_c::getAnmChrPair() const {
    return nullptr;
}

bool dNpcMotionPlayer_c::isBlendEnabled() const {
    return mBlendEnabled == true;
}

u32 dNpcMotionPlayer_c::calc(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile) {
    if (getStep(mStep) != nullptr && isAnmEnd()) {
        if (isLastLoop()) {
            if (!isLastStep()) {
                s32 nextStep = mStep + (isReverse() ? -1 : 1);
                mStep = nextStep;
                mLoop = 0;
                return setAnm(bodyMdl, faceMdl, resFile, false);
            }
        } else {
            mLoop++;
            restartAnm();
        }
    }
    return 0;
}

u32 dNpcMotionPlayer_c::setSeq(
    s32 seqNo, m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force, bool reverse
) {
    if (mpSeqList != nullptr && (force || mSeqNo != seqNo) && seqNo > 0 && seqNo < mpSeqList->mNumSeqs) {
        s32 step = 0;
        mReverse = reverse;
        field_0x13 = 0;
        if (mReverse) {
            step = getSeq(seqNo)->mNumSteps - 1;
        }
        mStep = step;
        mLoop = 0;
        mPrevSeqNo = mSeqNo;
        mSeqNo = seqNo;
        return setAnm(bodyMdl, faceMdl, resFile, force || mPrevSeqNo == 0);
    }
    return 0;
}

s32 dNpcMotionPlayer_c::getTotalFrames(s32 seqNo) const {
    return 0;
}

void dNpcMotionPlayer_c::reset() {
    mSeqNo = 0;
    mPrevSeqNo = 0;
    mStep = 0;
    mLoop = 0;
    mReverse = false;
    field_0x13 = 0;
}

const dNpcMotionSeq_c *dNpcMotionPlayer_c::getSeq(s32 seqNo) const {
    if (mpSeqList != nullptr && seqNo > 0 && seqNo < mpSeqList->mNumSeqs) {
        return &mpSeqList->mpSeqs[seqNo];
    }
    return nullptr;
}

u32 dNpcMotionPlayer_c::setAnm(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force) {
    return 0;
}

nw4r::g3d::ResFile dNpcMotionPlayer_c::getResFile(const char *arcName) const {
    return nw4r::g3d::ResFile(OarcManager::GetInstance()->getMdlFromArc2(arcName));
}

bool dNpcMotionPlayer_c::isAnmEnd() const {
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr) {
        if (anm->isStop()) {
            return true;
        }
        return anm->checkFrame(isReverse() ? 0.0f : anm->getEndFrame() - 1.0f);
    }
    return false;
}

m3d::anmChr_c *dNpcMotionPlayer_c::getAnmChr() const {
    return nullptr;
}

void dNpcMotionPlayer_c::restartAnm() {
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr && anm->getPlayMode() == m3d::PLAY_MODE_1) {
        anm->setFrameOnly(isReverse() ? anm->getEndFrame() - 1.0f : 0.0f);
    }
}

dNpcBodyMotionPlayer_c::dNpcBodyMotionPlayer_c(
    const dNpcMotionSeqList_c *seqList, const dNpcBodyMotion_c *motions, const dNpcAnmFile_c *chrFiles,
    const dNpcAnmFile_c *texSrtFiles, m3d::anmChr_c *anmChr, m3d::anmTexSrt_c *anmTexSrt, dNpcAnmChrPair_c *anmChrPair,
    dSoundSourceIf_c *soundSource
)
    : dNpcMotionPlayer_c(seqList), mpSoundSource(soundSource), mpSoundData(nullptr), mTexSrtEnabled(true) {
    mpMotions = motions;
    mpChrFiles = chrFiles;
    mpTexSrtFiles = texSrtFiles;
    mpAnmChr = anmChr;
    mpAnmTexSrt = anmTexSrt;
    mpAnmChrPair = anmChrPair;
    reset();
}

dNpcBodyMotionPlayer_c::~dNpcBodyMotionPlayer_c() {
    // The animation file also contains the sound data, so it can only be unloaded after all sounds stopped
    if (mpSoundSource != nullptr && mpSoundSource->hasPlayingSounds()) {
        do {
            VIWaitForRetrace();
        } while (mpSoundSource->hasPlayingSounds());
    }
}

m3d::anmChr_c *dNpcBodyMotionPlayer_c::getAnmChr() const {
    if (isBlendEnabled()) {
        return getAnmChrPair()->getCurrentAnm();
    }
    return mpAnmChr;
}

dNpcAnmChrPair_c *dNpcBodyMotionPlayer_c::getAnmChrPair() const {
    return mpAnmChrPair;
}

s32 dNpcBodyMotionPlayer_c::getTotalFrames(s32 seqNo) const {
    const dNpcMotionStep_c *step = getSeq(seqNo)->mpSteps;
    s32 total = 0;
    nw4r::g3d::ResFile file(nullptr);
    for (s32 i = 0; i < getSeq(seqNo)->mNumSteps; i++, step++) {
        s32 chrIdx = mpMotions[step->mMotionIdx].mChrIdx;
        file = getResFile(mpChrFiles[chrIdx].mpArcName);
        nw4r::g3d::ResAnmChr anm = file.GetResAnmChr(mpChrFiles[chrIdx].mpAnmName);
        total += step->mNumLoops * anm.GetNumFrame();
    }
    return total;
}

void dNpcBodyMotionPlayer_c::reset() {
    dNpcMotionPlayer_c::reset();
    mBlendFrames = 0.0f;
    field_0x30 = 0;
    field_0x34 = 0;
}

void dNpcBodyMotionPlayer_c::updateSound() {
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr) {
        setSoundFrame(anm->getFrame());
        setSoundRate(anm->getRate());
    }
}

u32 dNpcBodyMotionPlayer_c::setAnm(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force) {
    u32 changed = 0;
    const dNpcMotionStep_c *step = getStep(mStep);
    if (step == nullptr) {
        return 0;
    }

    s32 motionIdx = step->mMotionIdx;
    if (motionIdx < 0) {
        return 0;
    }

    s32 texSrtIdx = mpMotions[motionIdx].mTexSrtIdx;
    if (texSrtIdx >= 0 && faceMdl != nullptr && mTexSrtEnabled) {
        if (setAnmTexSrt(
                faceMdl, mpTexSrtFiles[texSrtIdx].mpAnmName, mpTexSrtFiles[texSrtIdx].mPlayMode,
                mpTexSrtFiles[texSrtIdx].mpArcName, resFile
            )) {
            changed |= CHANGED_BODY_TEX_SRT;
            field_0x30 = mpMotions[motionIdx].field_0xC;
            field_0x34 = mpMotions[motionIdx].field_0x8;
        }
    }

    s32 chrIdx = mpMotions[motionIdx].mChrIdx;
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr) {
        nw4r::g3d::AnmObjChrRes *res = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::AnmObjChrRes>(anm->getAnimObj());
        const char *anmName = res->GetResAnm().GetName();
        if (strequals(anmName, mpChrFiles[chrIdx].mpAnmName) && !force) {
            return changed;
        }
    }

    if (chrIdx >= 0 && bodyMdl != nullptr) {
        if (setAnmChr(
                bodyMdl, mpChrFiles[chrIdx].mpAnmName, mpChrFiles[chrIdx].mPlayMode, mpChrFiles[chrIdx].mpArcName,
                resFile
            )) {
            mBlendFrames = step->mBlendFrames;
            changed |= CHANGED_BODY_CHR;
        }
    }
    return changed;
}

bool dNpcBodyMotionPlayer_c::setAnmChr(
    m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
) {
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr && anm->IsBound() && anmName != nullptr) {
        nw4r::g3d::ResFile file = resFile;
        if (arcName != nullptr) {
            file = getResFile(arcName);
        }
        if (!file.IsValid()) {
            return false;
        }
        nw4r::g3d::ResAnmChr resAnm = file.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            return false;
        }

        if (isBlendEnabled()) {
            getAnmChrPair()->setAnm(*mdl, resAnm, mode, 0.0f);
            anm = getAnmChr();
        } else {
            anm->setAnm(*mdl, resAnm, mode);
        }
        anm->setRate(isReverse() ? -1.0f : 1.0f);
        anm->setFrameOnly(isReverse() ? anm->getEndFrame() - 1.0f : 0.0f);
        loadSound(anmName, file);
        updateSound();
        return true;
    }
    return false;
}

bool dNpcBodyMotionPlayer_c::setAnmTexSrt(
    m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
) {
    if (mpAnmTexSrt != nullptr && anmName != nullptr) {
        nw4r::g3d::ResFile file = resFile;
        if (arcName != nullptr) {
            file = getResFile(arcName);
        }
        if (!file.IsValid()) {
            return false;
        }
        nw4r::g3d::ResAnmTexSrt resAnm = file.GetResAnmTexSrt(anmName);
        if (!resAnm.IsValid()) {
            return false;
        }

        mpAnmTexSrt->setAnm(*mdl, resAnm, 0, mode);
        mpAnmTexSrt->setRate(isReverse() ? -1.0f : 1.0f, 0);
        mpAnmTexSrt->setFrame(isReverse() ? mpAnmTexSrt->getFrameMax(0) - 1.0f : 0.0f, 0);
        return true;
    }
    return false;
}

bool dNpcBodyMotionPlayer_c::loadSound(const char *anmName, nw4r::g3d::ResFile &resFile) {
    if (mpSoundSource == nullptr || !mpSoundSource->hasAnimSound()) {
        return true;
    }
    SizedString<64> name;
    name.sprintf("%s.brasd", anmName);
    mpSoundData = resFile.GetExternalData(name);
    mpSoundSource->load(mpSoundData, anmName);
    return true;
}

void dNpcBodyMotionPlayer_c::setSoundFrame(f32 frame) {
    if (mpSoundSource != nullptr) {
        mpSoundSource->setFrame(cM::minMaxLimit(frame, 0.0f, getAnmChr()->getEndFrame() - 1.0f));
    }
}

void dNpcBodyMotionPlayer_c::setSoundRate(f32 rate) {
    if (mpSoundSource != nullptr) {
        mpSoundSource->setRate(rate);
    }
}

dNpcFaceMotionPlayer_c::dNpcFaceMotionPlayer_c(
    const dNpcMotionSeqList_c *seqList, const dNpcFaceMotion_c *motions, const dNpcAnmFile_c *chrFiles,
    const dNpcAnmFile_c *texPatFiles, m3d::anmChr_c *anmChr, m3d::anmTexPat_c *anmTexPat, dNpcAnmChrPair_c *anmChrPair
)
    : dNpcMotionPlayer_c(seqList), mBlink(sBlinkParam) {
    mpMotions = motions;
    mpChrFiles = chrFiles;
    mpTexPatFiles = texPatFiles;
    mpAnmChr = anmChr;
    mpAnmTexPat = anmTexPat;
    mpAnmChrPair = anmChrPair;
    reset();
}

m3d::anmChr_c *dNpcFaceMotionPlayer_c::getAnmChr() const {
    if (isBlendEnabled()) {
        return getAnmChrPair()->getCurrentAnm();
    }
    return mpAnmChr;
}

dNpcAnmChrPair_c *dNpcFaceMotionPlayer_c::getAnmChrPair() const {
    return mpAnmChrPair;
}

s32 dNpcFaceMotionPlayer_c::getTotalFrames(s32 seqNo) const {
    const dNpcMotionStep_c *step = getSeq(seqNo)->mpSteps;
    s32 total = 0;
    nw4r::g3d::ResFile file(nullptr);
    for (s32 i = 0; i < getSeq(seqNo)->mNumSteps; i++, step++) {
        s32 chrIdx = mpMotions[step->mMotionIdx].mChrIdx;
        file = getResFile(mpChrFiles[chrIdx].mpArcName);
        nw4r::g3d::ResAnmChr anm = file.GetResAnmChr(mpChrFiles[chrIdx].mpAnmName);
        total += step->mNumLoops * anm.GetNumFrame();
    }
    return total;
}

void dNpcFaceMotionPlayer_c::reset() {
    dNpcMotionPlayer_c::reset();
    mBlendFrames = 0.0f;
    mBlinkEnabled = false;
}

u32 dNpcFaceMotionPlayer_c::setAnm(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force) {
    u32 changed = 0;
    const dNpcMotionStep_c *step = getStep(mStep);
    if (step == nullptr) {
        return 0;
    }

    s32 motionIdx = step->mMotionIdx;
    if (motionIdx < 0) {
        return 0;
    }

    s32 texPatIdx = mpMotions[motionIdx].mTexPatIdx;
    if (texPatIdx >= 0 && faceMdl != nullptr) {
        if (setAnmTexPat(
                faceMdl, mpTexPatFiles[texPatIdx].mpAnmName, mpTexPatFiles[texPatIdx].mPlayMode,
                mpTexPatFiles[texPatIdx].mpArcName, resFile
            )) {
            mBlinkEnabled = mpMotions[motionIdx].mBlink;
            mBlink.start(mBlinkEnabled ? mpAnmTexPat : nullptr);
            changed |= CHANGED_FACE_TEX_PAT;
        }
    }

    s32 chrIdx = mpMotions[motionIdx].mChrIdx;
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr) {
        nw4r::g3d::AnmObjChrRes *res = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::AnmObjChrRes>(anm->getAnimObj());
        const char *anmName = res->GetResAnm().GetName();
        if (strequals(anmName, mpChrFiles[chrIdx].mpAnmName) && !force) {
            return changed;
        }
    }

    if (chrIdx >= 0 && faceMdl != nullptr) {
        if (setAnmChr(
                faceMdl, mpChrFiles[chrIdx].mpAnmName, mpChrFiles[chrIdx].mPlayMode, mpChrFiles[chrIdx].mpArcName,
                resFile
            )) {
            mBlendFrames = step->mBlendFrames;
            changed |= CHANGED_FACE_CHR;
        }
    }
    return changed;
}

bool dNpcFaceMotionPlayer_c::setAnmChr(
    m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
) {
    m3d::anmChr_c *anm = getAnmChr();
    if (anm != nullptr && anm->IsBound() && anmName != nullptr) {
        nw4r::g3d::ResFile file = resFile;
        if (arcName != nullptr) {
            file = getResFile(arcName);
        }
        if (!file.IsValid()) {
            return false;
        }
        nw4r::g3d::ResAnmChr resAnm = file.GetResAnmChr(anmName);
        if (!resAnm.IsValid()) {
            return false;
        }

        if (isBlendEnabled()) {
            getAnmChrPair()->setAnm(*mdl, resAnm, mode, 0.0f);
            anm = getAnmChr();
        } else {
            anm->setAnm(*mdl, resAnm, mode);
        }
        anm->setRate(isReverse() ? -1.0f : 1.0f);
        anm->setFrameOnly(isReverse() ? anm->getEndFrame() - 1.0f : 0.0f);
        return true;
    }
    return false;
}

bool dNpcFaceMotionPlayer_c::setAnmTexPat(
    m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
) {
    if (mpAnmTexPat != nullptr && anmName != nullptr) {
        nw4r::g3d::ResFile file = resFile;
        if (arcName != nullptr) {
            file = getResFile(arcName);
            // The textures are always in the NPC's own archive
            file.Bind(resFile);
        }
        if (!file.IsValid()) {
            return false;
        }
        nw4r::g3d::ResAnmTexPat resAnm = file.GetResAnmTexPat(anmName);
        if (!resAnm.IsValid()) {
            return false;
        }

        mpAnmTexPat->setAnm(*mdl, resAnm, 0, mode);
        mpAnmTexPat->setRate(isReverse() ? -1.0f : 1.0f, 0);
        mpAnmTexPat->setFrame(isReverse() ? mpAnmTexPat->getFrameMax(0) - 1.0f : 0.0f, 0);
        return true;
    }
    return false;
}

dNpcAnm_c::dNpcAnm_c(
    const dNpcMotionSeqLists_c *seqLists, const dNpcBodyMotion_c *bodyMotions, const dNpcFaceMotion_c *faceMotions,
    const dNpcAnmFiles_c *anmFiles, m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl
) {
    mpSeqLists = seqLists;
    mpBodyMotions = bodyMotions;
    mpFaceMotions = faceMotions;
    mpAnmFiles = anmFiles;
    mpBodyMdl = bodyMdl;
    mpFaceMdl = faceMdl;
    mpBodyPlayer = nullptr;
    mpFacePlayer = nullptr;
    mNumNodes = 0;
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(mNodeTypes); i++) {
        mNodeTypes[i] = 0;
    }
    mNumBlendAnms = 0;
    mChangeFlags = 0;
    mPrevChangeFlags = 0;
    field_0xE8 = false;
    mHasSeparateFaceMdl = false;
    mStopTimer = 0;
    mIsFirstAnm = true;
    field_0xF1 = false;
}

dNpcAnm_c::~dNpcAnm_c() {}

bool dNpcAnm_c::create(
    nw4r::g3d::ResFile &resFile, mAllocator_c *allocator, m3d::anmChr_c *bodyAnmChr, m3d::anmChr_c *faceAnmChr,
    m3d::anmTexSrt_c *bodyAnmTexSrt, m3d::anmTexPat_c *faceAnmTexPat, dNpcAnmChrPair_c *bodyAnmChrPair,
    dNpcAnmChrPair_c *faceAnmChrPair, s32 numBlendAnms, dSoundSourceIf_c *soundSource, const char *rootNodeName,
    const char *headNodeName, u32 *pSize
) {
    mpBodyPlayer = new dNpcBodyMotionPlayer_c(
        &mpSeqLists->mBody, mpBodyMotions, mpAnmFiles->mpBodyChr, mpAnmFiles->mpBodyTexSrt, bodyAnmChr, bodyAnmTexSrt,
        bodyAnmChrPair, soundSource
    );
    if (mpBodyPlayer == nullptr) {
        return false;
    }

    mpFacePlayer = new dNpcFaceMotionPlayer_c(
        &mpSeqLists->mFace, mpFaceMotions, mpAnmFiles->mpFaceChr, mpAnmFiles->mpFaceTexPat, faceAnmChr, faceAnmTexPat,
        faceAnmChrPair
    );
    if (mpFacePlayer == nullptr) {
        return false;
    }

    nw4r::g3d::ResMdl mdl = mpBodyMdl->getResMdl();
    mNumNodes = mdl.GetResNodeNumEntries();
    for (s32 i = 0; i < mNumNodes; i++) {
        mNodeTypes[i] = 0;
    }

    bool isDouguya = strequals(mdl.GetName(), "Douguya");
    initNodeTypes(
        mNodeTypes, mdl.GetResNode(rootNodeName), mdl.GetResNode(rootNodeName), headNodeName, false, isDouguya
    );

    mNumBlendAnms = numBlendAnms;
    if (numBlendAnms > 1) {
        if (!mAnmChrBlend.create(mdl, numBlendAnms, allocator, pSize)) {
            return false;
        }
    }

    if (mpBodyMdl != nullptr && mpFaceMdl != nullptr && mpFaceMdl != mpBodyMdl) {
        mHasSeparateFaceMdl = true;
    } else {
        mHasSeparateFaceMdl = false;
    }

    disableBlend();
    if (hasBlend()) {
        enableBlend();
    }
    mChangeFlags = 0;
    mPrevChangeFlags = 0;
    mStopTimer = 0;
    return true;
}

void dNpcAnm_c::calc(nw4r::g3d::ResFile &resFile, dNpcAnmMdlCallback_c *callback, void *eyeCallback, void *headLook) {
    if (mStopTimer <= 0) {
        if (mpBodyPlayer != nullptr) {
            mChangeFlags |= mpBodyPlayer->calc(mpBodyMdl, mpFaceMdl, resFile);
        }
        if (mpFacePlayer != nullptr) {
            mChangeFlags |= mpFacePlayer->calc(mpBodyMdl, mpFaceMdl, resFile);
        }

        if (mpBodyPlayer != nullptr && headLook != nullptr && eyeCallback != nullptr) {
            if (mChangeFlags & dNpcMotionPlayer_c::CHANGED_BODY_TEX_SRT) {
                if (!field_0xF1 && mpBodyPlayer->getField_0x34() != 0) {
                    fn_8003B010(headLook, eyeCallback);
                } else {
                    fn_8003AFF0(headLook, eyeCallback);
                }
            }
        }

        if (callback != nullptr) {
            u8 nodeTypes = 0;
            if (mChangeFlags & dNpcMotionPlayer_c::CHANGED_BODY_CHR) {
                nodeTypes |= NODE_BODY;
            }
            if (mChangeFlags & dNpcMotionPlayer_c::CHANGED_FACE_CHR) {
                if (mpBodyMdl->getBlendRatio() < 1.0f) {
                    nodeTypes |= NODE_BODY | NODE_FACE;
                } else {
                    nodeTypes |= NODE_FACE;
                }
            }
            if (nodeTypes != 0) {
                callback->setBlendNodeTypes(mNodeTypes, nodeTypes);
            }
        }

        applyAnms();
        calcWeights();
        play();
        mPrevChangeFlags = mChangeFlags;
        mChangeFlags = 0;
    }

    if (mStopTimer != 0) {
        if (mStopTimer < 0) {
            mStopTimer = 0;
        } else {
            mStopTimer--;
        }
    }
}

void dNpcAnm_c::setBodyMotion(s32 seqNo, nw4r::g3d::ResFile &resFile, bool force, bool reverse) {
    if (mpBodyPlayer != nullptr) {
        mChangeFlags |= mpBodyPlayer->setSeq(seqNo, mpBodyMdl, mpFaceMdl, resFile, force, reverse);
    }
}

void dNpcAnm_c::setFaceMotion(s32 seqNo, nw4r::g3d::ResFile &resFile, bool force, bool reverse) {
    if (mpFacePlayer != nullptr) {
        mChangeFlags |= mpFacePlayer->setSeq(seqNo, mpBodyMdl, mpFaceMdl, resFile, force, reverse);
    }
}

bool dNpcAnm_c::isBodyMotionEnd() const {
    if (mpBodyPlayer != nullptr) {
        return mpBodyPlayer->isSeqEnd();
    }
    return false;
}

void dNpcAnm_c::setBodyBlendFrames(f32 blendFrames) {
    if (mpBodyPlayer != nullptr) {
        mpBodyPlayer->setBlendFrames(blendFrames);
    }
}

void dNpcAnm_c::setFaceBlendFrames(f32 blendFrames) {
    if (mpFacePlayer != nullptr) {
        mpFacePlayer->setBlendFrames(blendFrames);
    }
}

m3d::anmChrBlend_c *dNpcAnm_c::getAnmChrBlend() {
    return hasBlend() ? &mAnmChrBlend : nullptr;
}

bool dNpcAnm_c::isBodyAnmChanged() const {
    return (mPrevChangeFlags & dNpcMotionPlayer_c::CHANGED_BODY_CHR) != 0;
}

bool dNpcAnm_c::isFaceAnmChanged() const {
    return (mPrevChangeFlags & dNpcMotionPlayer_c::CHANGED_FACE_CHR) != 0;
}

bool dNpcAnm_c::enableBlend() {
    if (mpBodyPlayer != nullptr && mpBodyPlayer->enableBlend()) {
        if (mpFaceMdl != nullptr && mpFaceMdl == mpBodyMdl && mpFacePlayer != nullptr && !mpFacePlayer->enableBlend()) {
            disableBlend();
            return false;
        }
        return true;
    }
    disableBlend();
    return false;
}

void dNpcAnm_c::disableBlend() {
    if (mpBodyPlayer != nullptr) {
        mpBodyPlayer->disableBlend();
    }
    if (mpFacePlayer != nullptr) {
        mpFacePlayer->disableBlend();
    }
}

void dNpcAnm_c::setNodeType(s32 nodeId, u8 type) {
    if (nodeId > 0 && nodeId < mNumNodes) {
        mNodeTypes[nodeId] = type;
    }
}

void dNpcAnm_c::initNodeTypes(
    u8 *nodeTypes, nw4r::g3d::ResNode root, nw4r::g3d::ResNode node, const char *headNodeName, bool isInHead,
    bool isDouguya
) {
    if (!node.IsValid()) {
        return;
    }

    u32 nodeId = node.GetID();
    bool isFace = isInHead;
    if (isInHead) {
        isFace = strncmp(node.GetName(), "Brow", 4) == 0 || strncmp(node.GetName(), "Mouth", 5) == 0 ||
                 strncmp(node.GetName(), "Chin", 4) == 0 || strncmp(node.GetName(), "Lip", 3) == 0 ||
                 strncmp(node.GetName(), "Teeth", 5) == 0 || strncmp(node.GetName(), "Mustache", 8) == 0 ||
                 strncmp(node.GetName(), "Tongue", 6) == 0 || strncmp(node.GetName(), "Nose", 4) == 0 ||
                 strncmp(node.GetName(), "Cheek", 5) == 0;
    }
    nodeTypes[nodeId] = isFace ? NODE_FACE : NODE_BODY;

    if (node.GetChildNode().IsValid()) {
        initNodeTypes(
            nodeTypes, root, node.GetChildNode(), headNodeName, isInHead || strequals(node.GetName(), headNodeName),
            isDouguya
        );
    }
    if (node.GetNextSibling().IsValid()) {
        // Reusing node directly here does not match
        initNodeTypes(
            nodeTypes, root, nw4r::g3d::ResNode(node.ptr()).GetNextSibling(), headNodeName, isInHead, isDouguya
        );
    }
}

void dNpcAnm_c::bindNodes(nw4r::g3d::ResMdl mdl, m3d::anmChr_c *anm, u8 nodeType) {
    if (anm != nullptr) {
        nw4r::g3d::AnmObjChr *obj = static_cast<nw4r::g3d::AnmObjChr *>(anm->getAnimObj());
        obj->Release();
        for (s32 i = 0; i < mNumNodes; i++) {
            if (nodeType == mNodeTypes[i]) {
                obj->Bind(mdl, i, nw4r::g3d::AnmObjChr::BIND_ONE);
            }
        }
    }
}

bool dNpcAnm_c::attachBodyAnm(s32 firstIdx, m3d::anmChr_c *anm, f32 &blendFrames) {
    if (mpBodyMdl == nullptr) {
        return false;
    }
    if (anm == nullptr || !anm->IsBound()) {
        return false;
    }

    if (hasBlend()) {
        if (mpBodyPlayer != nullptr && mpBodyPlayer->isBlendEnabled()) {
            dNpcAnmChrPair_c *pair = mpBodyPlayer->getAnmChrPair();
            bindNodes(mpBodyMdl->getResMdl(), anm, NODE_BODY);
            pair->setBlendFrames(mpBodyPlayer->getBlendFrames());
            mAnmChrBlend.setWeight(firstIdx + pair->getPrevIdx(), 0.0f);
            mAnmChrBlend.attach(firstIdx + pair->getCurrentIdx(), anm, 1.0f);
            blendFrames = 0.0f;
            return true;
        }
        if (!mHasSeparateFaceMdl) {
            bindNodes(mpBodyMdl->getResMdl(), anm, NODE_BODY);
            mAnmChrBlend.attach(firstIdx, anm, 1.0f);
            return true;
        }
    }

    mpBodyMdl->setAnm(*anm, blendFrames);
    return false;
}

bool dNpcAnm_c::attachFaceAnm(s32 firstIdx, m3d::anmChr_c *anm, f32 &blendFrames) {
    if (mpFaceMdl == nullptr) {
        return false;
    }
    if (anm == nullptr || !anm->IsBound()) {
        return false;
    }

    if (hasBlend() && !mHasSeparateFaceMdl) {
        bindNodes(mpFaceMdl->getResMdl(), anm, NODE_FACE);
        if (mpFacePlayer != nullptr && mpFacePlayer->isBlendEnabled()) {
            dNpcAnmChrPair_c *pair = mpFacePlayer->getAnmChrPair();
            pair->setBlendFrames(mpFacePlayer->getBlendFrames());
            mAnmChrBlend.setWeight(firstIdx + pair->getPrevIdx(), 0.0f);
            mAnmChrBlend.attach(firstIdx + pair->getCurrentIdx(), anm, 1.0f);
            blendFrames = 0.0f;
            return true;
        }
        mAnmChrBlend.attach(firstIdx, anm, 1.0f);
        return true;
    }

    if (mpFaceMdl != mpBodyMdl) {
        mpFaceMdl->setAnm(*anm, blendFrames);
    }
    return false;
}

void dNpcAnm_c::applyAnms() {
    s32 firstIdx = 0;
    bool useBlend = false;
    f32 blendFrames = 0.0f;

    if (mpFacePlayer != nullptr) {
        if (mChangeFlags & dNpcMotionPlayer_c::CHANGED_FACE_CHR) {
            blendFrames = mpFacePlayer->getBlendFrames();
            if (mIsFirstAnm) {
                blendFrames = 0.0f;
            }
            useBlend |= attachFaceAnm(firstIdx, mpFacePlayer->getAnmChr(), blendFrames);
        }
        if (hasBlend() && mpFaceMdl != nullptr && mpFaceMdl == mpBodyMdl) {
            firstIdx += mpFacePlayer->getAnmChrPair() != nullptr ? 3 : 1;
        }
    }

    if (mpBodyPlayer != nullptr) {
        if (mChangeFlags & dNpcMotionPlayer_c::CHANGED_BODY_CHR) {
            blendFrames = mpBodyPlayer->getBlendFrames();
            if (mIsFirstAnm) {
                blendFrames = 0.0f;
            }
            useBlend |= attachBodyAnm(firstIdx, mpBodyPlayer->getAnmChr(), blendFrames);
        }
        if (hasBlend()) {
            firstIdx += mpBodyPlayer->getAnmChrPair() != nullptr ? 3 : 1;
        }
    }

    if (useBlend) {
        if (1.0f <= mpBodyMdl->getBlendRatio()) {
            mpBodyMdl->setAnm(mAnmChrBlend, blendFrames);
        } else if (mpBodyPlayer != nullptr) {
            mpBodyMdl->setAnm(mAnmChrBlend, mpBodyPlayer->getBlendFrames());
        }
    }
    mIsFirstAnm = false;
}

void dNpcAnm_c::calcWeights() {
    if (!hasBlend()) {
        return;
    }

    // Each player uses one animation, or three (current, previous, unused) if it has a pair
    s32 firstIdx = 0;
    if (mpFacePlayer != nullptr) {
        if (mpFacePlayer->getAnmChrPair() != nullptr) {
            mpFacePlayer->getAnmChrPair()->play();
            if (mpFacePlayer->isBlendEnabled() && !mHasSeparateFaceMdl) {
                mpFacePlayer->getAnmChrPair()->calcWeight(&mAnmChrBlend, firstIdx);
                mAnmChrBlend.setWeight(firstIdx + 2, 0.0f);
                firstIdx += 3;
            } else {
                mAnmChrBlend.setWeight(firstIdx, 0.0f);
                mAnmChrBlend.setWeight(firstIdx + 1, 0.0f);
                mAnmChrBlend.setWeight(firstIdx + 2, 1.0f);
                firstIdx += 3;
            }
        } else if (mpFaceMdl != nullptr && mpFaceMdl == mpBodyMdl) {
            mAnmChrBlend.setWeight(firstIdx, 1.0f);
            firstIdx += 1;
        }
    }

    if (mpBodyPlayer != nullptr) {
        if (mpBodyPlayer->getAnmChrPair() != nullptr) {
            mpBodyPlayer->getAnmChrPair()->play();
            if (mpBodyPlayer->isBlendEnabled()) {
                mpBodyPlayer->getAnmChrPair()->calcWeight(&mAnmChrBlend, firstIdx);
                mAnmChrBlend.setWeight(firstIdx + 2, 0.0f);
            } else {
                mAnmChrBlend.setWeight(firstIdx, 0.0f);
                mAnmChrBlend.setWeight(firstIdx + 1, 0.0f);
                mAnmChrBlend.setWeight(firstIdx + 2, 1.0f);
            }
        } else {
            mAnmChrBlend.setWeight(firstIdx, 1.0f);
        }
    }
}

void dNpcAnm_c::play() {
    if (mpBodyPlayer != nullptr) {
        if (!(mChangeFlags & dNpcMotionPlayer_c::CHANGED_BODY_CHR)) {
            if (!mHasSeparateFaceMdl && hasBlend() && !mpBodyPlayer->isBlendEnabled() &&
                mpBodyPlayer->getAnmChr() != nullptr) {
                mpBodyPlayer->getAnmChr()->play();
            }
            if (mpBodyPlayer->getAnmTexSrt() != nullptr) {
                mpBodyPlayer->getAnmTexSrt()->play();
            }
        }
        mpBodyPlayer->updateSound();
    }

    if (mpFacePlayer != nullptr) {
        // This checks the body and not CHANGED_FACE_CHR, probably a mistake in the original code
        if (!(mChangeFlags & dNpcMotionPlayer_c::CHANGED_BODY_CHR)) {
            if (!mHasSeparateFaceMdl && hasBlend() && !mpFacePlayer->isBlendEnabled() &&
                mpFacePlayer->getAnmChr() != nullptr) {
                mpFacePlayer->getAnmChr()->play();
            }
            mpFacePlayer->playTexPat();
        }
    }

    if (mpBodyMdl != nullptr) {
        mpBodyMdl->play();
    }
    if (mpFaceMdl != nullptr && mpFaceMdl != mpBodyMdl) {
        mpFaceMdl->play();
    }
}
