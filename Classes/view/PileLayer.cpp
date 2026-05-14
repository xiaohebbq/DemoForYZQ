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

#include "view/PileLayer.h"

#include <algorithm>
#include <new>

#include "view/CardSprite.h"

USING_NS_CC;

PileLayer* PileLayer::create(GameController* gameController, const Size& layerSize)
{
    auto pileLayer = new (std::nothrow) PileLayer();
    if (pileLayer != nullptr && pileLayer->initWithController(gameController, layerSize))
    {
        pileLayer->autorelease();
        return pileLayer;
    }

    delete pileLayer;
    return nullptr;
}

bool PileLayer::initWithController(GameController* gameController, const Size& layerSize)
{
    if (!Node::init())
    {
        return false;
    }

    _gameController = gameController;
    setContentSize(layerSize);
    setAnchorPoint(Vec2::ZERO);

    auto panelBackground = LayerColor::create(Color4B(15, 63, 41, 210), layerSize.width, layerSize.height);
    panelBackground->setAnchorPoint(Vec2::ZERO);
    panelBackground->setPosition(Vec2::ZERO);
    addChild(panelBackground, -1);

    _stockNode = Node::create();
    _stockNode->setPosition(Vec2(layerSize.width * 0.34f, layerSize.height * 0.52f));
    addChild(_stockNode);

    _wasteNode = Node::create();
    _wasteNode->setPosition(Vec2(layerSize.width * 0.72f, layerSize.height * 0.52f));
    addChild(_wasteNode);

    refresh();
    return true;
}

void PileLayer::refresh()
{
    rebuildStockPile();
    rebuildWastePile();
}

void PileLayer::setStockClickCallback(const std::function<void()>& stockClickCallback)
{
    _stockClickCallback = stockClickCallback;
    refresh();
}

Vec2 PileLayer::getStockWorldPosition() const
{
    if (_stockNode == nullptr)
    {
        return Vec2::ZERO;
    }

    return convertToWorldSpace(_stockNode->getPosition());
}

Vec2 PileLayer::getWasteWorldPosition() const
{
    if (_wasteNode == nullptr)
    {
        return Vec2::ZERO;
    }

    return convertToWorldSpace(_wasteNode->getPosition());
}

void PileLayer::rebuildStockPile()
{
    if (_stockNode == nullptr || _gameController == nullptr)
    {
        return;
    }

    _stockNode->removeAllChildren();

    const auto& stockCards = _gameController->getGameModel().getStockCards();
    if (stockCards.empty())
    {
        return;
    }

    const int visibleCardCount = 3;
    const int startIndex = std::max(0, static_cast<int>(stockCards.size()) - visibleCardCount);

    for (int i = startIndex; i < static_cast<int>(stockCards.size()); ++i)
    {
        CardModel stockCard = stockCards[i];
        stockCard.setFaceUp(false);

        auto stockSprite = CardSprite::create(stockCard);
        if (stockSprite == nullptr)
        {
            continue;
        }

        stockSprite->setClickable(_stockClickCallback != nullptr);
        stockSprite->setDimmed(false);
        stockSprite->setClickCallback([this](int) {
            if (_stockClickCallback == nullptr)
            {
                return;
            }

            _stockClickCallback();
        });
        stockSprite->setPosition(Vec2((i - startIndex) * 4.0f, (i - startIndex) * 4.0f));
        _stockNode->addChild(stockSprite, i - startIndex);
    }
}

void PileLayer::rebuildWastePile()
{
    if (_wasteNode == nullptr || _gameController == nullptr)
    {
        return;
    }

    _wasteNode->removeAllChildren();

    const CardModel* currentWasteCard = _gameController->getGameModel().getCurrentWasteCard();
    if (currentWasteCard == nullptr)
    {
        return;
    }

    CardModel wasteCard = *currentWasteCard;
    wasteCard.setFaceUp(true);

    auto wasteSprite = CardSprite::create(wasteCard);
    if (wasteSprite == nullptr)
    {
        return;
    }

    wasteSprite->setClickable(false);
    wasteSprite->setDimmed(false);
    wasteSprite->setPosition(Vec2::ZERO);
    _wasteNode->addChild(wasteSprite);
}
