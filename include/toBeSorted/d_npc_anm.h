#ifndef D_NPC_ANM_H
#define D_NPC_ANM_H

#include "common.h"
#include "d/snd/d_snd_source_if.h"
#include "m/m3d/m_anmchr.h"
#include "m/m3d/m_anmchrblend.h"
#include "m/m3d/m_anmtexpat.h"
#include "m/m3d/m_anmtexsrt.h"
#include "m/m3d/m_mdl.h"
#include "m/m_allocator.h"
#include "nw4r/g3d/res/g3d_resfile.h"
#include "nw4r/g3d/res/g3d_resnode.h"
#include "toBeSorted/mdl_base.h"

// NPC animation system. NPCs provide constant tables describing their motions, and a motion number
// selects a sequence of animations to be played on the body or on the face.

/** One animation in a motion sequence. */
struct dNpcMotionStep_c {
    /* 0x0 */ s32 mMotionIdx; ///< index into the body or face motion table
    /* 0x4 */ f32 mBlendFrames;
    /* 0x8 */ s32 mNumLoops;
};

struct dNpcMotionSeq_c {
    /* 0x0 */ s32 mNumSteps;
    /* 0x4 */ const dNpcMotionStep_c *mpSteps;
};

/** Sequence 0 is never played. */
struct dNpcMotionSeqList_c {
    /* 0x0 */ s32 mNumSeqs;
    /* 0x4 */ const dNpcMotionSeq_c *mpSeqs;
};

struct dNpcMotionSeqLists_c {
    /* 0x0 */ dNpcMotionSeqList_c mBody;
    /* 0x8 */ dNpcMotionSeqList_c mFace;
};

struct dNpcAnmFile_c {
    /* 0x0 */ const char *mpArcName; ///< nullptr to use the NPC's own archive
    /* 0x4 */ const char *mpAnmName;
    /* 0x8 */ m3d::playMode_e mPlayMode;
};

struct dNpcAnmFiles_c {
    /* 0x0 */ const dNpcAnmFile_c *mpBodyChr;
    /* 0x4 */ const dNpcAnmFile_c *mpBodyTexSrt;
    /* 0x8 */ const dNpcAnmFile_c *mpFaceChr;
    /* 0xC */ const dNpcAnmFile_c *mpFaceTexPat;
};

struct dNpcBodyMotion_c {
    /* 0x0 */ s32 mChrIdx;
    /* 0x4 */ s32 mTexSrtIdx;
    /* 0x8 */ s32 field_0x8;
    /* 0xC */ s32 field_0xC;
};

struct dNpcFaceMotion_c {
    /* 0x0 */ s32 mChrIdx;
    /* 0x4 */ s32 mTexPatIdx;
    /* 0x8 */ BOOL mBlink;
};

/** Plays an eye texture pattern at random intervals. */
class dNpcBlink_c {
public:
    struct Param {
        /* 0x0 */ s32 mMinInterval;
        /* 0x4 */ s32 mIntervalRange;
        /* 0x8 */ f32 mDoubleBlinkChance;
    };

    dNpcBlink_c(const Param &param);
    /* 0x08 */ virtual ~dNpcBlink_c() {}

    bool start(m3d::anmTexPat_c *anmTexPat);
    void calc();

    bool isActive() const {
        return mpAnmTexPat != nullptr;
    }

private:
    void setNextBlink();
    bool isDoubleBlink();

    /* 0x04 */ m3d::anmTexPat_c *mpAnmTexPat;
    /* 0x08 */ s32 mTimer;
    /* 0x0C */ s32 mNumBlinks;
    /* 0x10 */ s32 mNextNumBlinks;
    /* 0x14 */ Param mParam;
};

/** Blends into the current animation, but only for the nodes affected by the motion that changed. */
class dNpcAnmMdlCallback_c : public m3d::mdl_c::mdlCallback_c {
public:
    dNpcAnmMdlCallback_c() : mpNodeTypes(nullptr), mBlendNodeTypes(0) {}
    virtual ~dNpcAnmMdlCallback_c() {}

    virtual void ExecCallbackA(nw4r::g3d::ChrAnmResult *, nw4r::g3d::ResMdl, nw4r::g3d::FuncObjCalcWorld *) override;

    void setBlendNodeTypes(const u8 *nodeTypes, u8 mask) {
        mpNodeTypes = nodeTypes;
        mBlendNodeTypes = mask;
    }

private:
    /* 0x30 */ const u8 *mpNodeTypes;
    /* 0x34 */ u8 mBlendNodeTypes;
};

/** Alternates between two animations so that the previous one can be blended out. */
class dNpcAnmChrPair_c : public dMdl_c {
public:
    dNpcAnmChrPair_c(m3d::anmChr_c *anm0, m3d::anmChr_c *anm1);
    virtual ~dNpcAnmChrPair_c() {}

    bool setAnm(m3d::bmdl_c &mdl, nw4r::g3d::ResAnmChr anm, m3d::playMode_e mode, f32 blendFrames);
    void calcWeight(m3d::anmChrBlend_c *blend, s32 firstIdx);
    void setBlendFrames(f32 blendFrames);
    m3d::anmChr_c *getCurrentAnm() const;
    m3d::anmChr_c *getPrevAnm() const;
    s32 getCurrentIdx() const;
    s32 getPrevIdx() const;
    void play();
    bool isBlending() const;

private:
    /* 0x10 */ m3d::anmChr_c *mpAnms[2];
    /* 0x18 */ f32 mBlendTimer;
    /* 0x1C */ f32 mBlendFrames;
    /* 0x20 */ s32 mCurrentIdx;
    /* 0x24 */ UNKWORD field_0x24; // never accessed here, but NPCs allocate 0x28 bytes
};

/** Steps through the motion sequences of one part of the NPC. */
class dNpcMotionPlayer_c {
public:
    enum ChangeFlag_e {
        CHANGED_BODY_CHR = (1 << 0),
        CHANGED_FACE_CHR = (1 << 1),
        CHANGED_BODY_TEX_SRT = (1 << 2),
        CHANGED_FACE_TEX_PAT = (1 << 3),
    };

    dNpcMotionPlayer_c(const dNpcMotionSeqList_c *seqList);
    /* 0x08 */ virtual ~dNpcMotionPlayer_c() {}
    /* 0x0C */ virtual dNpcAnmChrPair_c *getAnmChrPair() const;
    /* 0x10 */ virtual m3d::anmChr_c *getAnmChr() const;
    /* 0x14 */ virtual s32 getTotalFrames(s32 seqNo) const;
    /* 0x18 */ virtual void reset();
    /* 0x1C */ virtual u32 setAnm(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force);

    const dNpcMotionStep_c *getStep(s32 step) const;
    bool enableBlend();
    bool isBlendEnabled() const;
    u32 calc(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile);
    u32
    setSeq(s32 seqNo, m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force, bool reverse);
    const dNpcMotionSeq_c *getSeq(s32 seqNo) const;
    nw4r::g3d::ResFile getResFile(const char *arcName) const;
    bool isAnmEnd() const;
    void restartAnm();

    void disableBlend() {
        mBlendEnabled = false;
    }

    bool isLastLoop() const {
        const dNpcMotionStep_c *step = getStep(mStep);
        return step != nullptr && mLoop + 1 >= step->mNumLoops;
    }

    bool isLastStep() {
        return isReverse() ? mStep - 1 < 0 : isLastStepOf(getSeq(mSeqNo));
    }

    bool isStepEnd() const {
        return isAnmEnd() && isLastLoop();
    }

    bool isSeqEnd() {
        return isStepEnd() && isLastStep();
    }

protected:
    bool isLastStepOf(const dNpcMotionSeq_c *seq) {
        return mStep + 1 >= seq->mNumSteps;
    }

    bool isReverse() const {
        return mReverse == true;
    }

    /* 0x04 */ const dNpcMotionSeqList_c *mpSeqList;
    /* 0x08 */ bool mBlendEnabled;
    /* 0x0A */ u16 mSeqNo;
    /* 0x0C */ u16 mPrevSeqNo;
    /* 0x0E */ u16 mStep;
    /* 0x10 */ u16 mLoop;
    /* 0x12 */ bool mReverse;
    /* 0x13 */ u8 field_0x13;
};

class dNpcBodyMotionPlayer_c : public dNpcMotionPlayer_c {
public:
    dNpcBodyMotionPlayer_c(
        const dNpcMotionSeqList_c *seqList, const dNpcBodyMotion_c *motions, const dNpcAnmFile_c *chrFiles,
        const dNpcAnmFile_c *texSrtFiles, m3d::anmChr_c *anmChr, m3d::anmTexSrt_c *anmTexSrt,
        dNpcAnmChrPair_c *anmChrPair, dSoundSourceIf_c *soundSource
    );
    /* 0x08 */ virtual ~dNpcBodyMotionPlayer_c();
    /* 0x0C */ virtual dNpcAnmChrPair_c *getAnmChrPair() const override;
    /* 0x10 */ virtual m3d::anmChr_c *getAnmChr() const override;
    /* 0x14 */ virtual s32 getTotalFrames(s32 seqNo) const override;
    /* 0x18 */ virtual void reset() override;
    /* 0x1C */ virtual u32
    setAnm(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force) override;

    void updateSound();

    m3d::anmTexSrt_c *getAnmTexSrt() const {
        return mpAnmTexSrt;
    }

    f32 getBlendFrames() const {
        return mBlendFrames;
    }

    void setBlendFrames(f32 blendFrames) {
        mBlendFrames = blendFrames;
    }

    s32 getField_0x34() const {
        return field_0x34;
    }

private:
    bool setAnmChr(
        m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
    );
    bool setAnmTexSrt(
        m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
    );
    bool loadSound(const char *anmName, nw4r::g3d::ResFile &resFile);
    void setSoundFrame(f32 frame);
    void setSoundRate(f32 rate);

    /* 0x14 */ const dNpcBodyMotion_c *mpMotions;
    /* 0x18 */ const dNpcAnmFile_c *mpChrFiles;
    /* 0x1C */ const dNpcAnmFile_c *mpTexSrtFiles;
    /* 0x20 */ m3d::anmChr_c *mpAnmChr;
    /* 0x24 */ m3d::anmTexSrt_c *mpAnmTexSrt;
    /* 0x28 */ dNpcAnmChrPair_c *mpAnmChrPair;
    /* 0x2C */ f32 mBlendFrames;
    /* 0x30 */ s32 field_0x30;
    /* 0x34 */ s32 field_0x34;
    /* 0x38 */ dSoundSourceIf_c *mpSoundSource;
    /* 0x3C */ void *mpSoundData;
    /* 0x40 */ bool mTexSrtEnabled;
};

class dNpcFaceMotionPlayer_c : public dNpcMotionPlayer_c {
public:
    dNpcFaceMotionPlayer_c(
        const dNpcMotionSeqList_c *seqList, const dNpcFaceMotion_c *motions, const dNpcAnmFile_c *chrFiles,
        const dNpcAnmFile_c *texPatFiles, m3d::anmChr_c *anmChr, m3d::anmTexPat_c *anmTexPat,
        dNpcAnmChrPair_c *anmChrPair
    );
    /* 0x08 */ virtual ~dNpcFaceMotionPlayer_c() {}
    /* 0x0C */ virtual dNpcAnmChrPair_c *getAnmChrPair() const override;
    /* 0x10 */ virtual m3d::anmChr_c *getAnmChr() const override;
    /* 0x14 */ virtual s32 getTotalFrames(s32 seqNo) const override;
    /* 0x18 */ virtual void reset() override;
    /* 0x1C */ virtual u32
    setAnm(m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl, nw4r::g3d::ResFile &resFile, bool force) override;

    void playTexPat() {
        if (mpAnmTexPat != nullptr) {
            if (mBlinkEnabled) {
                mBlink.calc();
            } else {
                mpAnmTexPat->play();
            }
        }
    }

    f32 getBlendFrames() const {
        return mBlendFrames;
    }

    void setBlendFrames(f32 blendFrames) {
        mBlendFrames = blendFrames;
    }

private:
    bool setAnmChr(
        m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
    );
    bool setAnmTexPat(
        m3d::mdl_c *mdl, const char *anmName, m3d::playMode_e mode, const char *arcName, nw4r::g3d::ResFile &resFile
    );

    static const dNpcBlink_c::Param sBlinkParam;

    /* 0x14 */ const dNpcFaceMotion_c *mpMotions;
    /* 0x18 */ const dNpcAnmFile_c *mpChrFiles;
    /* 0x1C */ const dNpcAnmFile_c *mpTexPatFiles;
    /* 0x20 */ m3d::anmChr_c *mpAnmChr;
    /* 0x24 */ m3d::anmTexPat_c *mpAnmTexPat;
    /* 0x28 */ dNpcAnmChrPair_c *mpAnmChrPair;
    /* 0x2C */ dNpcBlink_c mBlink;
    /* 0x4C */ f32 mBlendFrames;
    /* 0x50 */ BOOL mBlinkEnabled;
};

/**
 * Controls all animations of an NPC. The face may use the same model as the body, in which case
 * the nodes are split between both motions.
 */
class dNpcAnm_c : public dMdl_c {
public:
    enum NodeType_e {
        NODE_BODY = (1 << 0),
        NODE_FACE = (1 << 1),
    };

    dNpcAnm_c(
        const dNpcMotionSeqLists_c *seqLists, const dNpcBodyMotion_c *bodyMotions, const dNpcFaceMotion_c *faceMotions,
        const dNpcAnmFiles_c *anmFiles, m3d::mdl_c *bodyMdl, m3d::mdl_c *faceMdl
    );
    virtual ~dNpcAnm_c();

    bool create(
        nw4r::g3d::ResFile &resFile, mAllocator_c *allocator, m3d::anmChr_c *bodyAnmChr, m3d::anmChr_c *faceAnmChr,
        m3d::anmTexSrt_c *bodyAnmTexSrt, m3d::anmTexPat_c *faceAnmTexPat, dNpcAnmChrPair_c *bodyAnmChrPair,
        dNpcAnmChrPair_c *faceAnmChrPair, s32 numBlendAnms, dSoundSourceIf_c *soundSource, const char *rootNodeName,
        const char *headNodeName, u32 *pSize
    );
    void calc(nw4r::g3d::ResFile &resFile, dNpcAnmMdlCallback_c *callback, void *eyeCallback, void *headLook);
    void setBodyMotion(s32 seqNo, nw4r::g3d::ResFile &resFile, bool force, bool reverse);
    void setFaceMotion(s32 seqNo, nw4r::g3d::ResFile &resFile, bool force, bool reverse);
    bool isBodyMotionEnd() const;
    void setBodyBlendFrames(f32 blendFrames);
    void setFaceBlendFrames(f32 blendFrames);
    m3d::anmChrBlend_c *getAnmChrBlend();
    bool isBodyAnmChanged() const;
    bool isFaceAnmChanged() const;
    bool enableBlend();
    void disableBlend();
    void setNodeType(s32 nodeId, u8 type);

private:
    void initNodeTypes(
        u8 *nodeTypes, nw4r::g3d::ResNode root, nw4r::g3d::ResNode node, const char *headNodeName, bool isInHead,
        bool isDouguya
    );
    void bindNodes(nw4r::g3d::ResMdl mdl, m3d::anmChr_c *anm, u8 nodeType);
    bool attachBodyAnm(s32 firstIdx, m3d::anmChr_c *anm, f32 &blendFrames);
    bool attachFaceAnm(s32 firstIdx, m3d::anmChr_c *anm, f32 &blendFrames);
    void applyAnms();
    void calcWeights();
    void play();

    bool hasBlend() const {
        return mAnmChrBlend.getAnimObj() != nullptr;
    }

    /* 0x10 */ const dNpcMotionSeqLists_c *mpSeqLists;
    /* 0x14 */ const dNpcBodyMotion_c *mpBodyMotions;
    /* 0x18 */ const dNpcFaceMotion_c *mpFaceMotions;
    /* 0x1C */ const dNpcAnmFiles_c *mpAnmFiles;
    /* 0x20 */ m3d::mdl_c *mpBodyMdl;
    /* 0x24 */ m3d::mdl_c *mpFaceMdl;
    /* 0x28 */ dNpcBodyMotionPlayer_c *mpBodyPlayer;
    /* 0x2C */ dNpcFaceMotionPlayer_c *mpFacePlayer;
    /* 0x30 */ s32 mNumNodes;
    /* 0x34 */ u8 mNodeTypes[128];
    /* 0xB4 */ m3d::anmChrBlend_c mAnmChrBlend;
    /* 0xDC */ s32 mNumBlendAnms;
    /* 0xE0 */ u32 mPrevChangeFlags;
    /* 0xE4 */ u32 mChangeFlags;
    /* 0xE8 */ bool field_0xE8;
    /* 0xE9 */ bool mHasSeparateFaceMdl;
    /* 0xEC */ s32 mStopTimer; ///< animations do not advance while this is positive
    /* 0xF0 */ bool mIsFirstAnm;
    /* 0xF1 */ bool field_0xF1;
};

#endif
