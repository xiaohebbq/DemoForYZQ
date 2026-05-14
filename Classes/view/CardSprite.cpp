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

#include "view/CardSprite.h"

#include <new>

#include "audio/include/SimpleAudioEngine.h"

USING_NS_CC;
using namespace CocosDenshion;

namespace
{
constexpr int kFlipActionTag = 1001;
constexpr int kShakeActionTag = 1002;
constexpr bool kShowDebugBounds = false;
constexpr const char* kCardFlipSfxPath = "audio/card_flip.wav";
}

CardSprite* CardSprite::create(const CardModel& cardModel)
{
    auto cardSprite = new (std::nothrow) CardSprite();
    if (cardSprite != nullptr && cardSprite->initWithModel(cardModel))
    {
        cardSprite->autorelease();
        return cardSprite;
    }

    delete cardSprite;
    return nullptr;
}

bool CardSprite::initWithModel(const CardModel& cardModel)
{
    if (!Node::init())
    {
        return false;
    }

    setAnchorPoint(Vec2(0.5f, 0.5f));
    _cardModel = cardModel;

    rebuildFront();
    rebuildBack();
    _debugBounds = DrawNode::create();
    addChild(_debugBounds, 100);
    updateDebugBounds();
    refreshVisibility();
    refreshClickableState();

    auto touchListener = EventListenerTouchOneByOne::create();
    touchListener->setSwallowTouches(true);
    touchListener->onTouchBegan = [this](Touch* touch, Event* event) {
        CC_UNUSED_PARAM(event);
        return _clickable && isTouchInside(touch);
    };
    touchListener->onTouchEnded = [this](Touch* touch, Event* event) {
        CC_UNUSED_PARAM(event);

        if (!_clickable || !isTouchInside(touch))
        {
            return;
        }

        if (_clickCallback)
        {
            _clickCallback(getCardId());
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);

    return true;
}

void CardSprite::setCardModel(const CardModel& cardModel)
{
    _cardModel = cardModel;

    rebuildFront();
    rebuildBack();
    refreshVisibility();
    refreshClickableState();
}

const CardModel& CardSprite::getCardModel() const
{
    return _cardModel;
}

int CardSprite::getCardId() const
{
    return _cardModel.getCardId();
}

void CardSprite::showFront()
{
    _cardModel.setFaceUp(true);
    refreshVisibility();
}

void CardSprite::showBack()
{
    _cardModel.setFaceUp(false);
    refreshVisibility();
}

bool CardSprite::isFaceUp() const
{
    return _cardModel.isFaceUp();
}

void CardSprite::setClickable(bool clickable)
{
    _clickable = clickable;
    refreshClickableState();
}

bool CardSprite::isClickable() const
{
    return _clickable;
}

void CardSprite::setDimmed(bool dimmed)
{
    _dimmed = dimmed;
    refreshClickableState();
}

bool CardSprite::isDimmed() const
{
    return _dimmed;
}

void CardSprite::setClickCallback(const ClickCallback& clickCallback)
{
    _clickCallback = clickCallback;
}

void CardSprite::playFlipToFaceUp(const std::function<void()>& onComplete)
{
    playFlip(true, onComplete);
}

void CardSprite::playFlipToFaceDown(const std::function<void()>& onComplete)
{
    playFlip(false, onComplete);
}

void CardSprite::playShake(const std::function<void()>& onComplete)
{
    stopActionByTag(kShakeActionTag);

    auto shakeAction = Sequence::create(
        MoveBy::create(0.03f, Vec2(-12.0f, 0.0f)),
        MoveBy::create(0.03f, Vec2(24.0f, 0.0f)),
        MoveBy::create(0.03f, Vec2(-20.0f, 0.0f)),
        MoveBy::create(0.03f, Vec2(16.0f, 0.0f)),
        MoveBy::create(0.03f, Vec2(-8.0f, 0.0f)),
        CallFunc::create([onComplete]() {
            if (onComplete)
            {
                onComplete();
            }
        }),
        nullptr);
    shakeAction->setTag(kShakeActionTag);
    runAction(shakeAction);
}

bool CardSprite::isTouchInside(Touch* touch) const
{
    if (touch == nullptr)
    {
        return false;
    }

    const Size size = getContentSize();
    const Vec2 localPoint = convertToNodeSpace(touch->getLocation());
    const Rect bounds(0.0f, 0.0f, size.width, size.height);

    return bounds.containsPoint(localPoint);
}

void CardSprite::updateDebugBounds()
{
    if (_debugBounds == nullptr)
    {
        return;
    }

    _debugBounds->clear();
    if (!kShowDebugBounds)
    {
        return;
    }

    const Size size = getContentSize();
    const Color4F borderColor = _clickable
        ? Color4F(1.0f, 0.85f, 0.2f, 1.0f)
        : Color4F(0.55f, 0.55f, 0.55f, 1.0f);

    const Vec2 bottomLeft(0.0f, 0.0f);
    const Vec2 bottomRight(size.width, 0.0f);
    const Vec2 topRight(size.width, size.height);
    const Vec2 topLeft(0.0f, size.height);

    _debugBounds->drawLine(bottomLeft, bottomRight, borderColor);
    _debugBounds->drawLine(bottomRight, topRight, borderColor);
    _debugBounds->drawLine(topRight, topLeft, borderColor);
    _debugBounds->drawLine(topLeft, bottomLeft, borderColor);
}

void CardSprite::rebuildFront()
{
    if (_frontSprite != nullptr)
    {
        _frontSprite->removeFromParent();
        _frontSprite = nullptr;
    }

    _frontSprite = Sprite::create("card_general.png");
    if (_frontSprite == nullptr)
    {
        return;
    }

    _frontSprite->setCascadeOpacityEnabled(true);
    const Size cardSize = _frontSprite->getContentSize();
    setContentSize(cardSize);

    auto smallRank = Sprite::create(_cardModel.getSmallRankSpritePath());
    auto topSuit = Sprite::create(_cardModel.getSuitSpritePath());
    auto bigRank = Sprite::create(_cardModel.getBigRankSpritePath());

    if (smallRank != nullptr)
    {
        smallRank->setAnchorPoint(Vec2(0.0f, 1.0f));
        smallRank->setPosition(Vec2(12.0f, cardSize.height - 10.0f));
        _frontSprite->addChild(smallRank);
    }

    if (topSuit != nullptr)
    {
        topSuit->setAnchorPoint(Vec2(1.0f, 1.0f));
        topSuit->setPosition(Vec2(cardSize.width - 12.0f, cardSize.height - 14.0f));
        _frontSprite->addChild(topSuit);
    }

    if (bigRank != nullptr)
    {
        bigRank->setPosition(Vec2(cardSize.width * 0.5f, cardSize.height * 0.56f));
        _frontSprite->addChild(bigRank);
    }

    _frontSprite->setPosition(Vec2(cardSize.width * 0.5f, cardSize.height * 0.5f));
    addChild(_frontSprite);
    updateDebugBounds();
}

void CardSprite::rebuildBack()
{
    if (_backSprite != nullptr)
    {
        _backSprite->removeFromParent();
        _backSprite = nullptr;
    }

    _backSprite = Sprite::create("card_back.png");
    if (_backSprite == nullptr)
    {
        _backSprite = Sprite::create("card_general.png");
        if (_backSprite == nullptr)
        {
            return;
        }
    }

    _backSprite->setCascadeOpacityEnabled(true);
    Size cardSize = getContentSize();
    if (cardSize.width <= 0.0f || cardSize.height <= 0.0f)
    {
        cardSize = _backSprite->getContentSize();
        setContentSize(cardSize);
    }

    const Size backTextureSize = _backSprite->getContentSize();
    if (backTextureSize.width > 0.0f && backTextureSize.height > 0.0f)
    {
        _backSprite->setScaleX(cardSize.width / backTextureSize.width);
        _backSprite->setScaleY(cardSize.height / backTextureSize.height);
    }

    _backSprite->setPosition(Vec2(cardSize.width * 0.5f, cardSize.height * 0.5f));
    addChild(_backSprite);
    updateDebugBounds();
}

void CardSprite::refreshVisibility()
{
    if (_frontSprite != nullptr)
    {
        _frontSprite->setVisible(_cardModel.isFaceUp() && !_cardModel.isRemoved());
    }

    if (_backSprite != nullptr)
    {
        _backSprite->setVisible(!_cardModel.isFaceUp() && !_cardModel.isRemoved());
    }
}

void CardSprite::refreshClickableState()
{
    const GLubyte opacity = _dimmed ? 175 : 255;

    if (_frontSprite != nullptr)
    {
        _frontSprite->setOpacity(opacity);
    }

    if (_backSprite != nullptr)
    {
        _backSprite->setOpacity(opacity);
    }

    updateDebugBounds();
}

void CardSprite::playFlip(bool targetFaceUp, const std::function<void()>& onComplete)
{
    stopActionByTag(kFlipActionTag);
    SimpleAudioEngine::getInstance()->playEffect(kCardFlipSfxPath, false);
    const float scaleX = getScaleX();
    const float scaleY = getScaleY();

    auto flipAction = Sequence::create(
        ScaleTo::create(0.08f, 0.0f, scaleY),
        CallFunc::create([this, targetFaceUp]() {
            if (targetFaceUp)
            {
                this->showFront();
            }
            else
            {
                this->showBack();
            }
        }),
        ScaleTo::create(0.08f, scaleX, scaleY),
        CallFunc::create([onComplete]() {
            if (onComplete)
            {
                onComplete();
            }
        }),
        nullptr);
    flipAction->setTag(kFlipActionTag);
    runAction(flipAction);
}
