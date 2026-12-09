#ifndef D_D2D_H
#define D_D2D_H

#include "egg/core/eggHeap.h"
#include "m/m2d.h"
#include "m/m_color.h"

namespace d2d {

void create(EGG::Heap *);
void defaultSet();
void drawBefore();
void draw();

void setLytAllocator();

// Draws a solid-coloured rectangle in screen space. The name is a placeholder.
class ColorRect_c : public m2d::Base_c {
public:
    ColorRect_c(mColor color, u8 priority, f32 top, f32 bottom, f32 left, f32 right);
    virtual ~ColorRect_c() {}
    virtual void draw() override;

    /* 0x10 */ f32 mTop;
    /* 0x14 */ f32 mBottom;
    /* 0x18 */ f32 mLeft;
    /* 0x1C */ f32 mRight;
    /* 0x20 */ mColor mColor;
};

} // namespace d2d

#endif
