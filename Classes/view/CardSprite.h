/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#ifndef __CARD_SPRITE_H__
#define __CARD_SPRITE_H__

#include <functional>

#include "cocos2d.h"
#include "model/CardModel.h"

class CardSprite : public cocos2d::Node
{
public:
    using ClickCallback = std::function<void(int)>;

    static CardSprite* create(const CardModel& cardModel);

    bool initWithModel(const CardModel& cardModel);

    void setCardModel(const CardModel& cardModel);
    const CardModel& getCardModel() const;

    int getCardId() const;

    void showFront();
    void showBack();
    bool isFaceUp() const;

    void setClickable(bool clickable);
    bool isClickable() const;
    void setDimmed(bool dimmed);
    bool isDimmed() const;

    void setClickCallback(const ClickCallback& clickCallback);
    void playFlipToFaceUp(const std::function<void()>& onComplete = nullptr);
    void playFlipToFaceDown(const std::function<void()>& onComplete = nullptr);
    void playShake(const std::function<void()>& onComplete = nullptr);

private:
    void updateDebugBounds();
    bool isTouchInside(cocos2d::Touch* touch) const;
    void rebuildFront();
    void rebuildBack();
    void refreshVisibility();
    void refreshClickableState();
    void playFlip(bool targetFaceUp, const std::function<void()>& onComplete);

    CardModel _cardModel;
    cocos2d::Sprite* _frontSprite = nullptr;
    cocos2d::Sprite* _backSprite = nullptr;
    cocos2d::DrawNode* _debugBounds = nullptr;
    bool _clickable = true;
    bool _dimmed = false;
    ClickCallback _clickCallback;
};

#endif // __CARD_SPRITE_H__
