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

#include "GameScene.h"

#include <algorithm>
#include <array>
#include <memory>

#include "audio/include/SimpleAudioEngine.h"
#include "view/CardSprite.h"
#include "view/PileLayer.h"

USING_NS_CC;
using namespace CocosDenshion;

namespace
{
constexpr const char* kCardActionSfxPath = "audio/card_action.mp3";
constexpr const char* kCardFlipSfxPath = "audio/card_flip.wav";
constexpr const char* kShuffleSfxPath = "audio/shuffle.mp3";
constexpr const char* kRulesWikiUrl = "https://t7le908iko.feishu.cn/wiki/Ezs8wxq9Gi3Pi2kq32NcVCRHnif";
const std::array<const char*, 7> kComboNoteSfxPaths = {{
    "audio/combo_do.wav",
    "audio/combo_re.wav",
    "audio/combo_mi.wav",
    "audio/combo_fa.wav",
    "audio/combo_sol.wav",
    "audio/combo_la.wav",
    "audio/combo_si.wav",
}};
constexpr const char* kUndoLabelText = u8"\u64A4\u9500";
constexpr const char* kUndoAllLabelText = u8"\u5168\u90E8\u64A4\u9500";
constexpr const char* kNewGameLabelText = u8"\u65B0\u5EFA";
constexpr const char* kFloatingNoticeText =
    u8"\u8BE5 Demo \u4EC5\u7528\u4E8E\u62DB\u8058\u6D4B\u8BD5\nRecruitment Test Build Only";
constexpr float kBoardCardScale = 0.49f;
constexpr float kDealCardInterval = 0.09f;
constexpr float kDealCardDuration = 0.22f;

struct BoardSlotLayout
{
    Vec2 position;
};

const std::array<BoardSlotLayout, 28> kTriPeaksLayout = {{
    {Vec2(255.0f, GameScene::MAIN_AREA_BOTTOM + 1096.0f)},   // Peak 1 top
    {Vec2(540.0f, GameScene::MAIN_AREA_BOTTOM + 1096.0f)},   // Peak 2 top
    {Vec2(825.0f, GameScene::MAIN_AREA_BOTTOM + 1096.0f)},   // Peak 3 top

    {Vec2(207.5f, GameScene::MAIN_AREA_BOTTOM + 984.0f)},    // Peak 1 row 2 left
    {Vec2(302.5f, GameScene::MAIN_AREA_BOTTOM + 984.0f)},    // Peak 1 row 2 right
    {Vec2(492.5f, GameScene::MAIN_AREA_BOTTOM + 984.0f)},    // Peak 2 row 2 left
    {Vec2(587.5f, GameScene::MAIN_AREA_BOTTOM + 984.0f)},    // Peak 2 row 2 right
    {Vec2(777.5f, GameScene::MAIN_AREA_BOTTOM + 984.0f)},    // Peak 3 row 2 left
    {Vec2(872.5f, GameScene::MAIN_AREA_BOTTOM + 984.0f)},    // Peak 3 row 2 right

    {Vec2(160.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 1 row 3 left
    {Vec2(255.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 1 row 3 center
    {Vec2(350.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 1 row 3 right
    {Vec2(445.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 2 row 3 left
    {Vec2(540.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 2 row 3 center
    {Vec2(635.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 2 row 3 right
    {Vec2(730.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 3 row 3 left
    {Vec2(825.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 3 row 3 center
    {Vec2(920.0f, GameScene::MAIN_AREA_BOTTOM + 872.0f)},    // Peak 3 row 3 right

    {Vec2(112.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 0
    {Vec2(207.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 1
    {Vec2(302.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 2
    {Vec2(397.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 3
    {Vec2(492.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 4
    {Vec2(587.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 5
    {Vec2(682.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 6
    {Vec2(777.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 7
    {Vec2(872.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 8
    {Vec2(967.5f, GameScene::MAIN_AREA_BOTTOM + 760.0f)},    // Bottom row 9
}};

const CardModel* findCardById(const std::vector<CardModel>& cards, int cardId)
{
    for (const auto& card : cards)
    {
        if (card.getCardId() == cardId)
        {
            return &card;
        }
    }

    return nullptr;
}

bool containsCardId(const std::vector<int>& cardIds, int cardId)
{
    for (int value : cardIds)
    {
        if (value == cardId)
        {
            return true;
        }
    }

    return false;
}

std::vector<int> collectFlipToFaceUpIds(const std::vector<CardModel>& beforeCards, const std::vector<CardModel>& afterCards)
{
    std::vector<int> result;
    for (const auto& afterCard : afterCards)
    {
        if (afterCard.isRemoved())
        {
            continue;
        }

        const CardModel* beforeCard = findCardById(beforeCards, afterCard.getCardId());
        if (beforeCard == nullptr || beforeCard->isRemoved())
        {
            continue;
        }

        if (!beforeCard->isFaceUp() && afterCard.isFaceUp())
        {
            result.push_back(afterCard.getCardId());
        }
    }

    return result;
}

std::vector<int> collectFlipToFaceDownIds(const std::vector<CardModel>& beforeCards, const std::vector<CardModel>& afterCards)
{
    std::vector<int> result;
    for (const auto& afterCard : afterCards)
    {
        if (afterCard.isRemoved())
        {
            continue;
        }

        const CardModel* beforeCard = findCardById(beforeCards, afterCard.getCardId());
        if (beforeCard == nullptr || beforeCard->isRemoved())
        {
            continue;
        }

        if (beforeCard->isFaceUp() && !afterCard.isFaceUp())
        {
            result.push_back(afterCard.getCardId());
        }
    }

    return result;
}

bool hasEffectFile(const char* filePath)
{
    return !FileUtils::getInstance()->fullPathForFilename(filePath).empty();
}

void playSoundEffect(const char* filePath)
{
    if (!hasEffectFile(filePath))
    {
        return;
    }

    SimpleAudioEngine::getInstance()->playEffect(filePath, false);
}
}

Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    const Vec2 origin = Director::getInstance()->getVisibleOrigin();

    auto pileArea = LayerColor::create(Color4B(28, 64, 42, 255), DESIGN_WIDTH, STOCK_AREA_HEIGHT);
    pileArea->setAnchorPoint(Vec2::ZERO);
    pileArea->setPosition(origin);
    addChild(pileArea);

    auto mainArea = LayerColor::create(Color4B(21, 103, 62, 255), DESIGN_WIDTH, MAIN_AREA_HEIGHT);
    mainArea->setAnchorPoint(Vec2::ZERO);
    mainArea->setPosition(origin + Vec2(0.0f, MAIN_AREA_BOTTOM));
    addChild(mainArea);

    createFloatingNotice();

    _effectLayer = Node::create();
    if (_effectLayer == nullptr)
    {
        CCLOG("Failed to create effect layer.");
        return false;
    }
    _effectLayer->setAnchorPoint(Vec2::ZERO);
    _effectLayer->setPosition(origin);
    addChild(_effectLayer, 60);

    preloadSoundEffects();

    _gameController.restartGame();

    const auto& deck = _gameController.getGameModel().getDeck();
    if (deck.size() != 52)
    {
        CCLOG("Deck creation failed. Card count: %zu", deck.size());
        return false;
    }

    _pileLayer = PileLayer::create(&_gameController, Size(PILE_PANEL_WIDTH, PILE_PANEL_HEIGHT));
    if (_pileLayer == nullptr)
    {
        CCLOG("Failed to create pile layer.");
        return false;
    }
    _pileLayer->setPosition(Vec2((DESIGN_WIDTH - PILE_PANEL_WIDTH) * 0.5f, PILE_PANEL_BOTTOM));
    _pileLayer->setStockClickCallback([this]() {
        handleStockTapped();
    });
    pileArea->addChild(_pileLayer, 5);

    constexpr float controlBarWidth = 660.0f;
    constexpr float controlBarHeight = 84.0f;
    const float controlBarBottom = PILE_PANEL_BOTTOM + PILE_PANEL_HEIGHT + 18.0f;

    auto controlBarShadow = LayerColor::create(Color4B(0, 0, 0, 42), controlBarWidth, controlBarHeight);
    auto controlBarBackground = LayerColor::create(Color4B(12, 52, 34, 236), controlBarWidth, controlBarHeight);
    if (controlBarShadow == nullptr || controlBarBackground == nullptr)
    {
        CCLOG("Failed to create control bar panel.");
        return false;
    }

    const float controlBarLeft = (DESIGN_WIDTH - controlBarWidth) * 0.5f;
    controlBarShadow->setAnchorPoint(Vec2::ZERO);
    controlBarShadow->setPosition(Vec2(controlBarLeft + 4.0f, controlBarBottom - 4.0f));
    pileArea->addChild(controlBarShadow, 7);

    controlBarBackground->setAnchorPoint(Vec2::ZERO);
    controlBarBackground->setPosition(Vec2(controlBarLeft, controlBarBottom));
    pileArea->addChild(controlBarBackground, 8);

    auto createControlButtonNode = [](const char* titleText,
                                      const Color4B& backgroundColor,
                                      const Color4B& textColor,
                                      float scale) {
        auto container = LayerColor::create(backgroundColor, 180.0f, 56.0f);
        if (container == nullptr)
        {
            return static_cast<Node*>(nullptr);
        }

        auto textLabel = Label::createWithSystemFont(titleText, "Arial", 26);
        if (textLabel == nullptr)
        {
            return static_cast<Node*>(nullptr);
        }

        textLabel->setTextColor(textColor);
        textLabel->enableShadow(Color4B(0, 0, 0, 120), Size(2.0f, -2.0f), 1);
        textLabel->setPosition(Vec2(90.0f, 28.0f));
        container->addChild(textLabel);

        container->setScale(scale);
        return static_cast<Node*>(container);
    };

    auto undoNormalNode = createControlButtonNode(
        kUndoLabelText,
        Color4B(167, 77, 48, 255),
        Color4B(245, 245, 230, 255),
        1.0f);
    auto undoSelectedNode = createControlButtonNode(
        kUndoLabelText,
        Color4B(142, 63, 39, 255),
        Color4B(225, 225, 210, 255),
        0.97f);
    if (undoNormalNode == nullptr || undoSelectedNode == nullptr)
    {
        CCLOG("Failed to create undo button.");
        return false;
    }

    _undoMenuItem = MenuItemSprite::create(undoNormalNode, undoSelectedNode, [this](Ref*) {
        handleUndoTapped();
    });
    if (_undoMenuItem == nullptr)
    {
        CCLOG("Failed to create undo menu item.");
        return false;
    }
    _undoMenuItem->setPosition(Vec2(120.0f, controlBarHeight * 0.5f));

    auto undoAllNormalNode = createControlButtonNode(
        kUndoAllLabelText,
        Color4B(48, 95, 72, 255),
        Color4B(236, 244, 234, 255),
        1.0f);
    auto undoAllSelectedNode = createControlButtonNode(
        kUndoAllLabelText,
        Color4B(39, 78, 59, 255),
        Color4B(216, 224, 214, 255),
        0.97f);
    if (undoAllNormalNode == nullptr || undoAllSelectedNode == nullptr)
    {
        CCLOG("Failed to create undo all button.");
        return false;
    }

    _undoAllMenuItem = MenuItemSprite::create(undoAllNormalNode, undoAllSelectedNode, [this](Ref*) {
        handleUndoAllTapped();
    });
    if (_undoAllMenuItem == nullptr)
    {
        CCLOG("Failed to create undo all menu item.");
        return false;
    }
    _undoAllMenuItem->setPosition(Vec2(controlBarWidth * 0.5f, controlBarHeight * 0.5f));

    auto newGameNormalNode = createControlButtonNode(
        kNewGameLabelText,
        Color4B(55, 108, 79, 255),
        Color4B(242, 248, 238, 255),
        1.0f);
    auto newGameSelectedNode = createControlButtonNode(
        kNewGameLabelText,
        Color4B(44, 89, 66, 255),
        Color4B(220, 230, 218, 255),
        0.97f);
    if (newGameNormalNode == nullptr || newGameSelectedNode == nullptr)
    {
        CCLOG("Failed to create new game button.");
        return false;
    }

    _newGameMenuItem = MenuItemSprite::create(newGameNormalNode, newGameSelectedNode, [this](Ref*) {
        restartGame();
    });
    if (_newGameMenuItem == nullptr)
    {
        CCLOG("Failed to create new game menu item.");
        return false;
    }
    _newGameMenuItem->setPosition(Vec2(controlBarWidth - 120.0f, controlBarHeight * 0.5f));

    auto menu = Menu::create(_undoMenuItem, _undoAllMenuItem, _newGameMenuItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    controlBarBackground->addChild(menu, 5);

    _boardLayer = Node::create();
    _boardLayer->setAnchorPoint(Vec2::ZERO);
    _boardLayer->setPosition(origin);
    addChild(_boardLayer, 10);

    scheduleUpdate();
    startInitialDealAnimation();

    CCLOG("Deck created successfully. Card count: %zu", deck.size());

    return true;
}

void GameScene::update(float delta)
{
    Scene::update(delta);
    updateFloatingNotice(delta);
}

void GameScene::createFloatingNotice()
{
    const Vec2 origin = Director::getInstance()->getVisibleOrigin();

    _floatingNoticeLabel = Label::createWithSystemFont(kFloatingNoticeText, "Arial", 34);
    if (_floatingNoticeLabel == nullptr)
    {
        return;
    }

    _floatingNoticeLabel->setAnchorPoint(Vec2(0.5f, 0.5f));
    _floatingNoticeLabel->setAlignment(TextHAlignment::CENTER, TextVAlignment::CENTER);
    _floatingNoticeLabel->setTextColor(Color4B(240, 248, 235, 82));
    _floatingNoticeLabel->enableShadow(Color4B(0, 0, 0, 70), Size(2.0f, -2.0f), 1);
    _floatingNoticeLabel->setScale(0.92f);
    _floatingNoticeLabel->setRotation(-8.0f);
    _floatingNoticeLabel->setPosition(origin + Vec2(DESIGN_WIDTH * 0.5f, DESIGN_HEIGHT * 0.66f));
    addChild(_floatingNoticeLabel, 1);
}

void GameScene::updateFloatingNotice(float delta)
{
    if (_floatingNoticeLabel == nullptr)
    {
        return;
    }

    const Vec2 origin = Director::getInstance()->getVisibleOrigin();
    const Size visibleSize = Director::getInstance()->getVisibleSize();
    const Size labelSize = _floatingNoticeLabel->getContentSize();
    const float halfWidth = labelSize.width * _floatingNoticeLabel->getScaleX() * 0.5f;
    const float halfHeight = labelSize.height * _floatingNoticeLabel->getScaleY() * 0.5f;

    const float minX = origin.x + halfWidth + 24.0f;
    const float maxX = origin.x + visibleSize.width - halfWidth - 24.0f;
    const float minY = origin.y + halfHeight + 24.0f;
    const float maxY = origin.y + visibleSize.height - halfHeight - 24.0f;

    Vec2 nextPosition = _floatingNoticeLabel->getPosition() + _floatingNoticeVelocity * delta;

    if (nextPosition.x <= minX)
    {
        nextPosition.x = minX;
        _floatingNoticeVelocity.x *= -1.0f;
    }
    else if (nextPosition.x >= maxX)
    {
        nextPosition.x = maxX;
        _floatingNoticeVelocity.x *= -1.0f;
    }

    if (nextPosition.y <= minY)
    {
        nextPosition.y = minY;
        _floatingNoticeVelocity.y *= -1.0f;
    }
    else if (nextPosition.y >= maxY)
    {
        nextPosition.y = maxY;
        _floatingNoticeVelocity.y *= -1.0f;
    }

    _floatingNoticeLabel->setPosition(nextPosition);
}

void GameScene::preloadSoundEffects()
{
    auto simpleAudio = SimpleAudioEngine::getInstance();
    simpleAudio->setEffectsVolume(1.0f);

    const std::array<const char*, 10> soundPaths = {{
        kCardActionSfxPath,
        kCardFlipSfxPath,
        kShuffleSfxPath,
        kComboNoteSfxPaths[0],
        kComboNoteSfxPaths[1],
        kComboNoteSfxPaths[2],
        kComboNoteSfxPaths[3],
        kComboNoteSfxPaths[4],
        kComboNoteSfxPaths[5],
        kComboNoteSfxPaths[6],
    }};

    for (const char* soundPath : soundPaths)
    {
        const std::string fullPath = FileUtils::getInstance()->fullPathForFilename(soundPath);
        if (fullPath.empty())
        {
            CCLOG("Failed to preload sound effect. File not found: %s", soundPath);
            continue;
        }

        simpleAudio->preloadEffect(soundPath);
        CCLOG("Preloaded sound effect: %s", fullPath.c_str());
    }
}

void GameScene::startInitialDealAnimation()
{
    if (_boardLayer == nullptr || _pileLayer == nullptr)
    {
        refreshGameView();
        return;
    }

    resetMatchStreak();

    if (_effectLayer != nullptr)
    {
        _effectLayer->removeAllChildren();
    }

    _boardLayer->removeAllChildren();
    _pileLayer->refresh();
    _isAnimating = true;
    updateUndoButtonState();

    playSoundEffect(kShuffleSfxPath);

    const Vec2 stockStartPosition = _boardLayer->convertToNodeSpace(_pileLayer->getStockWorldPosition());
    const int totalCards = static_cast<int>(kTriPeaksLayout.size());
    auto completedCount = std::make_shared<int>(0);
    auto finalizeCard = [this, completedCount, totalCards]() {
        ++(*completedCount);
        if (*completedCount >= totalCards)
        {
            _isAnimating = false;
            refreshGameView();
        }
    };

    int dealIndex = 0;
    for (int slotIndex = 0; slotIndex < totalCards; ++slotIndex)
    {
        const CardModel* boardCardModel = findBoardCardModelAtSlot(slotIndex);
        if (boardCardModel == nullptr || boardCardModel->isRemoved())
        {
            finalizeCard();
            ++dealIndex;
            continue;
        }

        CardModel displayModel = *boardCardModel;
        const bool shouldFlipToFaceUp = displayModel.isFaceUp();
        displayModel.setFaceUp(false);

        auto cardSprite = CardSprite::create(displayModel);
        if (cardSprite == nullptr)
        {
            finalizeCard();
            ++dealIndex;
            continue;
        }

        cardSprite->setClickable(false);
        cardSprite->setDimmed(false);
        cardSprite->setOpacity(0);
        cardSprite->setScale(1.0f);
        cardSprite->setPosition(stockStartPosition);
        _boardLayer->addChild(cardSprite);

        const float delay = kDealCardInterval * static_cast<float>(dealIndex);
        auto moveInAction = Spawn::create(
            EaseSineOut::create(MoveTo::create(kDealCardDuration, kTriPeaksLayout[slotIndex].position)),
            FadeIn::create(0.06f),
            ScaleTo::create(kDealCardDuration, kBoardCardScale),
            nullptr);

        cardSprite->runAction(Sequence::create(
            DelayTime::create(delay),
            moveInAction,
            CallFunc::create([cardSprite, shouldFlipToFaceUp, finalizeCard]() {
                if (shouldFlipToFaceUp)
                {
                    cardSprite->playFlipToFaceUp(finalizeCard);
                    return;
                }

                finalizeCard();
            }),
            nullptr));
        ++dealIndex;
    }
}

void GameScene::buildBoardCardViews(const std::vector<int>& flipToFaceUpIds, const std::vector<int>& flipToFaceDownIds)
{
    if (_boardLayer == nullptr)
    {
        return;
    }

    _boardLayer->removeAllChildren();
    int queuedFlipIndex = 0;

    for (int slotIndex = 0; slotIndex < static_cast<int>(kTriPeaksLayout.size()); ++slotIndex)
    {
        const CardModel* boardCardModel = findBoardCardModelAtSlot(slotIndex);
        if (boardCardModel == nullptr || boardCardModel->isRemoved())
        {
            continue;
        }

        CardModel displayModel = *boardCardModel;
        const bool shouldFlipToFaceUp = containsCardId(flipToFaceUpIds, boardCardModel->getCardId());
        const bool shouldFlipToFaceDown = containsCardId(flipToFaceDownIds, boardCardModel->getCardId());

        if (shouldFlipToFaceUp)
        {
            displayModel.setFaceUp(false);
        }
        else if (shouldFlipToFaceDown)
        {
            displayModel.setFaceUp(true);
        }

        auto cardSprite = CardSprite::create(displayModel);
        if (cardSprite == nullptr)
        {
            continue;
        }

        cardSprite->setTag(boardCardModel->getCardId() + 1);
        cardSprite->setClickable(true);
        cardSprite->setDimmed(false);
        cardSprite->setScale(kBoardCardScale);
        cardSprite->setClickCallback([this](int cardId) {
            handleBoardCardTapped(cardId);
        });
        cardSprite->setPosition(kTriPeaksLayout[slotIndex].position);
        _boardLayer->addChild(cardSprite);

        if (shouldFlipToFaceUp)
        {
            const float flipDelay = 0.05f * static_cast<float>(queuedFlipIndex++);
            cardSprite->runAction(Sequence::create(
                DelayTime::create(flipDelay),
                CallFunc::create([cardSprite]() {
                    cardSprite->playFlipToFaceUp();
                }),
                nullptr));
        }
        else if (shouldFlipToFaceDown)
        {
            const float flipDelay = 0.05f * static_cast<float>(queuedFlipIndex++);
            cardSprite->runAction(Sequence::create(
                DelayTime::create(flipDelay),
                CallFunc::create([cardSprite]() {
                    cardSprite->playFlipToFaceDown();
                }),
                nullptr));
        }
    }
}

void GameScene::refreshGameView(const std::vector<int>& flipToFaceUpIds, const std::vector<int>& flipToFaceDownIds)
{
    buildBoardCardViews(flipToFaceUpIds, flipToFaceDownIds);
    if (_pileLayer != nullptr)
    {
        _pileLayer->refresh();
    }
    updateUndoButtonState();
    updateResultEffects();
}

void GameScene::updateUndoButtonState()
{
    const bool hasModalPopup = _resultPopup != nullptr || _rulesPopup != nullptr;
    const bool canUseUndo = _gameController.canUndo() && !_isAnimating && !hasModalPopup;
    if (_undoMenuItem != nullptr)
    {
        _undoMenuItem->setEnabled(canUseUndo);
        _undoMenuItem->setOpacity(canUseUndo ? 255 : 140);
    }

    if (_undoAllMenuItem != nullptr)
    {
        _undoAllMenuItem->setEnabled(canUseUndo);
        _undoAllMenuItem->setOpacity(canUseUndo ? 255 : 140);
    }

    if (_newGameMenuItem != nullptr)
    {
        const bool canCreateNew = !_isAnimating && !hasModalPopup;
        _newGameMenuItem->setEnabled(canCreateNew);
        _newGameMenuItem->setOpacity(canCreateNew ? 255 : 180);
    }
}

void GameScene::updateResultEffects()
{
    if (_gameController.isWin())
    {
        startWinFireworks();
        showResultPopup(true);
        return;
    }

    if (_gameController.isLose())
    {
        stopWinFireworks();
        showResultPopup(false);
        return;
    }

    stopWinFireworks();
    hideResultPopup();
}

void GameScene::startWinFireworks()
{
    if (_isWinFireworksActive)
    {
        return;
    }

    _isWinFireworksActive = true;
    spawnWinFireworkBurst();
    schedule([this](float) {
        spawnWinFireworkBurst();
    }, 0.85f, CC_REPEAT_FOREVER, 0.85f, "win_fireworks_loop");
}

void GameScene::stopWinFireworks()
{
    if (!_isWinFireworksActive)
    {
        return;
    }

    _isWinFireworksActive = false;
    unschedule("win_fireworks_loop");

    if (_effectLayer != nullptr)
    {
        _effectLayer->removeAllChildren();
    }
}

void GameScene::spawnWinFireworkBurst()
{
    if (_effectLayer == nullptr)
    {
        return;
    }

    const std::array<Vec2, 5> fireworkPositions = {{
        Vec2(160.0f, 1820.0f),
        Vec2(340.0f, 1560.0f),
        Vec2(540.0f, 1880.0f),
        Vec2(760.0f, 1600.0f),
        Vec2(920.0f, 1800.0f),
    }};

    for (const auto& position : fireworkPositions)
    {
        auto fireworks = ParticleFireworks::create();
        if (fireworks == nullptr)
        {
            continue;
        }

        fireworks->setPosition(position);
        fireworks->setDuration(0.18f);
        fireworks->setAutoRemoveOnFinish(true);
        fireworks->setScale(0.75f);
        _effectLayer->addChild(fireworks);

        fireworks->runAction(Sequence::create(
            DelayTime::create(0.2f),
            CallFunc::create([fireworks]() {
                fireworks->stopSystem();
            }),
            nullptr));
    }
}

void GameScene::handleBoardCardTapped(int cardId)
{
    if (_isAnimating || _resultPopup != nullptr || _rulesPopup != nullptr)
    {
        return;
    }

    auto cardSprite = findBoardCardSprite(cardId);
    if (cardSprite == nullptr)
    {
        return;
    }

    if (_gameController.canPlayBoardCard(cardId))
    {
        animateBoardMatch(cardId);
        return;
    }

    _isAnimating = true;
    updateUndoButtonState();
    cardSprite->playShake([this]() {
        _isAnimating = false;
        showRulesPopup();
    });
}

void GameScene::handleStockTapped()
{
    if (_isAnimating || _resultPopup != nullptr || _rulesPopup != nullptr)
    {
        return;
    }

    animateStockDraw();
}

void GameScene::handleUndoTapped()
{
    if (_isAnimating || _resultPopup != nullptr || _rulesPopup != nullptr || !_gameController.canUndo())
    {
        return;
    }

    animateUndo();
}

void GameScene::handleUndoAllTapped()
{
    if (_isAnimating || _resultPopup != nullptr || _rulesPopup != nullptr || !_gameController.canUndo())
    {
        return;
    }

    while (_gameController.undoLastMove())
    {
    }

    resetMatchStreak();
    refreshGameView();
}

void GameScene::animateBoardMatch(int cardId)
{
    if (_pileLayer == nullptr || _effectLayer == nullptr)
    {
        return;
    }

    const CardModel* boardCardModel = findBoardCardModel(cardId);
    if (boardCardModel == nullptr)
    {
        return;
    }

    const std::vector<CardModel> beforeBoardCards = _gameController.getGameModel().getBoardCards();

    CardModel flyingModel = *boardCardModel;
    flyingModel.setFaceUp(true);

    auto flyingCard = CardSprite::create(flyingModel);
    if (flyingCard == nullptr)
    {
        if (_gameController.onBoardCardClicked(cardId))
        {
            ++_matchStreak;
            playBoardMatchFeedback();
            refreshGameView();
        }
        return;
    }

    const Vec2 startPosition = _effectLayer->convertToNodeSpace(getBoardCardWorldPosition(cardId));
    const Vec2 targetPosition = _effectLayer->convertToNodeSpace(_pileLayer->getWasteWorldPosition());

    if (!_gameController.onBoardCardClicked(cardId))
    {
        flyingCard->removeFromParent();
        return;
    }

    ++_matchStreak;
    playBoardMatchFeedback();

    const std::vector<CardModel> afterBoardCards = _gameController.getGameModel().getBoardCards();
    const std::vector<int> flipToFaceUpIds = collectFlipToFaceUpIds(beforeBoardCards, afterBoardCards);

    _isAnimating = true;
    buildBoardCardViews(flipToFaceUpIds, {});
    updateUndoButtonState();

    flyingCard->setClickable(false);
    flyingCard->setDimmed(false);
    flyingCard->setScale(kBoardCardScale);
    flyingCard->setPosition(startPosition);
    _effectLayer->addChild(flyingCard, 100);

    flyingCard->runAction(Sequence::create(
        Spawn::create(
            EaseSineInOut::create(MoveTo::create(0.26f, targetPosition)),
            ScaleTo::create(0.26f, 1.0f),
            nullptr),
        CallFunc::create([this, flyingCard]() {
            flyingCard->removeFromParent();
            if (_pileLayer != nullptr)
            {
                _pileLayer->refresh();
            }
            _isAnimating = false;
            updateUndoButtonState();
            updateResultEffects();
        }),
        nullptr));
}

void GameScene::animateStockDraw()
{
    if (_pileLayer == nullptr || _effectLayer == nullptr)
    {
        return;
    }

    const auto& stockCards = _gameController.getGameModel().getStockCards();
    if (stockCards.empty())
    {
        return;
    }

    CardModel flyingModel = stockCards.back();
    flyingModel.setFaceUp(false);

    auto flyingCard = CardSprite::create(flyingModel);
    if (flyingCard == nullptr)
    {
        if (_gameController.onStockClicked())
        {
            resetMatchStreak();
            refreshGameView();
        }
        return;
    }

    const Vec2 startPosition = _effectLayer->convertToNodeSpace(_pileLayer->getStockWorldPosition());
    const Vec2 targetPosition = _effectLayer->convertToNodeSpace(_pileLayer->getWasteWorldPosition());

    if (!_gameController.onStockClicked())
    {
        flyingCard->removeFromParent();
        return;
    }

    resetMatchStreak();
    _isAnimating = true;
    updateUndoButtonState();

    flyingCard->setClickable(false);
    flyingCard->setDimmed(false);
    flyingCard->setPosition(startPosition);
    _effectLayer->addChild(flyingCard, 100);

    flyingCard->runAction(Sequence::create(
        DelayTime::create(0.1f),
        CallFunc::create([flyingCard]() {
            flyingCard->playFlipToFaceUp();
        }),
        nullptr));

    flyingCard->runAction(Sequence::create(
        EaseSineInOut::create(MoveTo::create(0.28f, targetPosition)),
        CallFunc::create([this, flyingCard]() {
            flyingCard->removeFromParent();
            _isAnimating = false;
            refreshGameView();
        }),
        nullptr));
}

void GameScene::animateUndo()
{
    if (_pileLayer == nullptr || _effectLayer == nullptr)
    {
        return;
    }

    const MoveRecord* moveRecord = _gameController.getLastMoveRecord();
    if (moveRecord == nullptr)
    {
        return;
    }

    const MoveRecord moveData = *moveRecord;
    const CardModel* currentWasteCard = _gameController.getGameModel().getCurrentWasteCard();
    const bool hasCurrentWasteCard = currentWasteCard != nullptr;
    CardModel wasteCardBeforeUndo;
    if (hasCurrentWasteCard)
    {
        wasteCardBeforeUndo = *currentWasteCard;
    }
    const std::vector<CardModel> beforeBoardCards = _gameController.getGameModel().getBoardCards();

    if (!_gameController.undoLastMove())
    {
        return;
    }

    resetMatchStreak();
    const std::vector<CardModel> afterBoardCards = _gameController.getGameModel().getBoardCards();
    std::vector<int> flipToFaceDownIds = collectFlipToFaceDownIds(beforeBoardCards, afterBoardCards);

    if (moveData.type == MoveRecord::MoveType::BoardMatch)
    {
        const CardModel* restoredCard = findBoardCardModel(moveData.sourceCardId);
        if (restoredCard != nullptr && !restoredCard->isFaceUp() && !containsCardId(flipToFaceDownIds, moveData.sourceCardId))
        {
            flipToFaceDownIds.push_back(moveData.sourceCardId);
        }
    }

    if (!hasCurrentWasteCard)
    {
        refreshGameView({}, flipToFaceDownIds);
        return;
    }

    CardModel flyingModel = wasteCardBeforeUndo;
    flyingModel.setFaceUp(true);

    auto flyingCard = CardSprite::create(flyingModel);
    if (flyingCard == nullptr)
    {
        resetMatchStreak();
        refreshGameView({}, flipToFaceDownIds);
        return;
    }

    _isAnimating = true;
    updateUndoButtonState();

    const Vec2 startPosition = _effectLayer->convertToNodeSpace(_pileLayer->getWasteWorldPosition());
    Vec2 targetPosition = startPosition;

    flyingCard->setClickable(false);
    flyingCard->setDimmed(false);
    flyingCard->setPosition(startPosition);
    _effectLayer->addChild(flyingCard, 100);

    if (moveData.type == MoveRecord::MoveType::BoardMatch)
    {
        targetPosition = _effectLayer->convertToNodeSpace(getBoardCardWorldPosition(moveData.sourceCardId));

        flyingCard->runAction(Sequence::create(
            Spawn::create(
                EaseSineInOut::create(MoveTo::create(0.26f, targetPosition)),
                ScaleTo::create(0.26f, kBoardCardScale),
                nullptr),
            CallFunc::create([this, flyingCard, flipToFaceDownIds]() {
                flyingCard->removeFromParent();
                _isAnimating = false;
                refreshGameView({}, flipToFaceDownIds);
            }),
            nullptr));
        return;
    }

    targetPosition = _effectLayer->convertToNodeSpace(_pileLayer->getStockWorldPosition());
    flyingCard->runAction(Sequence::create(
        DelayTime::create(0.1f),
        CallFunc::create([flyingCard]() {
            flyingCard->playFlipToFaceDown();
        }),
        nullptr));

    flyingCard->runAction(Sequence::create(
        EaseSineInOut::create(MoveTo::create(0.26f, targetPosition)),
        CallFunc::create([this, flyingCard]() {
            flyingCard->removeFromParent();
            _isAnimating = false;
            refreshGameView();
        }),
        nullptr));
}

void GameScene::playBoardMatchFeedback()
{
    if (_matchStreak <= 0)
    {
        playSoundEffect(kCardActionSfxPath);
        return;
    }

    const int noteIndex = std::min(_matchStreak - 1, static_cast<int>(kComboNoteSfxPaths.size()) - 1);
    const char* notePath = kComboNoteSfxPaths[noteIndex];
    if (hasEffectFile(notePath))
    {
        playSoundEffect(notePath);
        return;
    }

    playSoundEffect(kCardActionSfxPath);
}

void GameScene::resetMatchStreak()
{
    _matchStreak = 0;
}

void GameScene::restartGame()
{
    hideResultPopup();
    hideRulesPopup();
    stopWinFireworks();

    resetMatchStreak();
    _isAnimating = false;
    if (_effectLayer != nullptr)
    {
        _effectLayer->removeAllChildren();
    }

    _gameController.restartGame();
    startInitialDealAnimation();
}

void GameScene::showRulesPopup()
{
    if (_rulesPopup != nullptr)
    {
        return;
    }

    auto overlay = LayerColor::create(Color4B(0, 0, 0, 115), DESIGN_WIDTH, DESIGN_HEIGHT);
    if (overlay == nullptr)
    {
        updateUndoButtonState();
        return;
    }

    overlay->setAnchorPoint(Vec2::ZERO);
    overlay->setPosition(Director::getInstance()->getVisibleOrigin());

    auto swallowListener = EventListenerTouchOneByOne::create();
    swallowListener->setSwallowTouches(true);
    swallowListener->onTouchBegan = [](Touch*, Event*) {
        return true;
    };
    overlay->getEventDispatcher()->addEventListenerWithSceneGraphPriority(swallowListener, overlay);

    auto panel = LayerColor::create(Color4B(24, 70, 48, 244), 760.0f, 560.0f);
    if (panel != nullptr)
    {
        panel->setIgnoreAnchorPointForPosition(false);
        panel->setAnchorPoint(Vec2(0.5f, 0.5f));
        panel->setPosition(Vec2(DESIGN_WIDTH * 0.5f, DESIGN_HEIGHT * 0.57f));
        panel->setScale(0.88f);
        overlay->addChild(panel);

        auto title = Label::createWithSystemFont(u8"\u6D88\u9664\u89C4\u5219", "Arial", 52);
        if (title != nullptr)
        {
            title->setTextColor(Color4B(245, 245, 230, 255));
            title->setPosition(Vec2(380.0f, 490.0f));
            panel->addChild(title);
        }

        const std::string rulesText =
            u8"1. \u53EA\u80FD\u70B9\u51FB\u5DF2\u7ECF\u7FFB\u5F00\u7684\u4E3B\u724C\u3002\n"
            u8"2. \u88AB\u906E\u6321\u7684\u724C\uFF0C\u9700\u8981\u5148\u6D88\u9664\u4E0B\u5C42\u5173\u8054\u724C\u540E\u624D\u4F1A\u7FFB\u5F00\u3002\n"
            u8"3. \u4E3B\u724C\u70B9\u6570\u5FC5\u987B\u4E0E\u5F53\u524D\u5E95\u724C\u76F8\u5DEE 1 \u624D\u80FD\u6D88\u9664\u3002\n"
            u8"4. A \u53EF\u4EE5\u8FDE\u63A5 2 \u548C K\uFF0CK \u53EF\u4EE5\u8FDE\u63A5 Q \u548C A\u3002";
        auto rulesLabel = Label::createWithSystemFont(
            rulesText,
            "Arial",
            28,
            Size(620.0f, 220.0f),
            TextHAlignment::LEFT,
            TextVAlignment::CENTER);
        if (rulesLabel != nullptr)
        {
            rulesLabel->setAnchorPoint(Vec2(0.5f, 0.5f));
            rulesLabel->setTextColor(Color4B(231, 239, 228, 255));
            rulesLabel->setPosition(Vec2(380.0f, 335.0f));
            panel->addChild(rulesLabel);
        }

        auto hintLabel = Label::createWithSystemFont(
            u8"\u5B8C\u6574\u89C4\u5219\u6587\u6863\uFF08\u6253\u5F00\u6D4F\u89C8\u5668\uFF0C\u53EF\u80FD\u9700\u8981\u98DE\u4E66\u767B\u5F55\uFF09\uFF1A",
            "Arial",
            22,
            Size(620.0f, 0.0f),
            TextHAlignment::LEFT,
            TextVAlignment::CENTER);
        if (hintLabel != nullptr)
        {
            hintLabel->setAnchorPoint(Vec2(0.5f, 0.5f));
            hintLabel->setTextColor(Color4B(198, 215, 198, 255));
            hintLabel->setPosition(Vec2(380.0f, 195.0f));
            panel->addChild(hintLabel);
        }

        auto urlLabel = Label::createWithSystemFont(
            kRulesWikiUrl,
            "Arial",
            18,
            Size(620.0f, 60.0f),
            TextHAlignment::CENTER,
            TextVAlignment::CENTER);
        if (urlLabel != nullptr)
        {
            urlLabel->setAnchorPoint(Vec2(0.5f, 0.5f));
            urlLabel->setTextColor(Color4B(146, 212, 246, 255));
            urlLabel->setPosition(Vec2(380.0f, 140.0f));
            panel->addChild(urlLabel);
        }

        auto openLabel = Label::createWithSystemFont(u8"\u67E5\u770B\u5B8C\u6574\u89C4\u5219", "Arial", 28);
        auto closeLabel = Label::createWithSystemFont(u8"\u6211\u77E5\u9053\u4E86", "Arial", 28);
        if (openLabel != nullptr && closeLabel != nullptr)
        {
            openLabel->setTextColor(Color4B(255, 245, 225, 255));
            closeLabel->setTextColor(Color4B(236, 244, 234, 255));

            auto openItem = MenuItemLabel::create(openLabel, [](Ref*) {
                const bool opened = Application::getInstance()->openURL(kRulesWikiUrl);
                if (!opened)
                {
                    CCLOG("Failed to open rules URL: %s", kRulesWikiUrl);
                }
            });
            auto closeItem = MenuItemLabel::create(closeLabel, [this](Ref*) {
                hideRulesPopup();
            });

            if (openItem != nullptr && closeItem != nullptr)
            {
                openItem->setPosition(Vec2(260.0f, 62.0f));
                closeItem->setPosition(Vec2(500.0f, 62.0f));
                auto menu = Menu::create(openItem, closeItem, nullptr);
                menu->setPosition(Vec2::ZERO);
                panel->addChild(menu);
            }
        }

        panel->runAction(EaseBackOut::create(ScaleTo::create(0.18f, 1.0f)));
    }

    addChild(overlay, 119);
    _rulesPopup = overlay;
    updateUndoButtonState();
}
void GameScene::hideRulesPopup()
{
    if (_rulesPopup != nullptr)
    {
        _rulesPopup->removeFromParent();
        _rulesPopup = nullptr;
    }

    updateUndoButtonState();
}

void GameScene::showResultPopup(bool didWin)
{
    const int popupType = didWin ? 1 : 2;
    if (_resultPopup != nullptr && _resultPopupType == popupType)
    {
        return;
    }

    hideRulesPopup();
    hideResultPopup();
    _resultPopupType = popupType;

    auto overlay = LayerColor::create(Color4B(0, 0, 0, 115), DESIGN_WIDTH, DESIGN_HEIGHT);
    if (overlay == nullptr)
    {
        return;
    }

    overlay->setAnchorPoint(Vec2::ZERO);
    overlay->setPosition(Director::getInstance()->getVisibleOrigin());

    auto swallowListener = EventListenerTouchOneByOne::create();
    swallowListener->setSwallowTouches(true);
    swallowListener->onTouchBegan = [](Touch*, Event*) {
        return true;
    };
    overlay->getEventDispatcher()->addEventListenerWithSceneGraphPriority(swallowListener, overlay);

    auto panel = LayerColor::create(Color4B(24, 70, 48, 240), 620.0f, 340.0f);
    if (panel != nullptr)
    {
        panel->setIgnoreAnchorPointForPosition(false);
        panel->setAnchorPoint(Vec2(0.5f, 0.5f));
        panel->setPosition(Vec2(DESIGN_WIDTH * 0.5f, DESIGN_HEIGHT * 0.57f));
        panel->setScale(0.88f);
        overlay->addChild(panel);

        auto title = Label::createWithSystemFont(didWin ? "You Win!" : "No More Moves", "Arial", 54);
        auto subtitle = Label::createWithSystemFont(didWin ? "Great job." : "Try again.", "Arial", 28);
        if (title != nullptr)
        {
            title->setTextColor(Color4B(245, 245, 230, 255));
            title->setPosition(Vec2(310.0f, 230.0f));
            panel->addChild(title);
        }
        if (subtitle != nullptr)
        {
            subtitle->setTextColor(Color4B(220, 230, 220, 255));
            subtitle->setPosition(Vec2(310.0f, 176.0f));
            panel->addChild(subtitle);
        }

        auto restartLabel = Label::createWithSystemFont("Restart", "Arial", 32);
        if (restartLabel != nullptr)
        {
            restartLabel->setTextColor(Color4B(255, 245, 225, 255));

            auto restartItem = MenuItemLabel::create(restartLabel, [this](Ref*) {
                restartGame();
            });
            if (restartItem != nullptr)
            {
                restartItem->setPosition(Vec2(310.0f, 86.0f));
                auto restartMenu = Menu::create(restartItem, nullptr);
                restartMenu->setPosition(Vec2::ZERO);
                panel->addChild(restartMenu);
            }
        }

        panel->runAction(EaseBackOut::create(ScaleTo::create(0.18f, 1.0f)));
    }

    addChild(overlay, 120);
    _resultPopup = overlay;
    updateUndoButtonState();
}

void GameScene::hideResultPopup()
{
    if (_resultPopup != nullptr)
    {
        _resultPopup->removeFromParent();
        _resultPopup = nullptr;
    }

    _resultPopupType = 0;
    updateUndoButtonState();
}

const CardModel* GameScene::findBoardCardModelAtSlot(int slotIndex) const
{
    const auto& boardCards = _gameController.getGameModel().getBoardCards();
    if (slotIndex < 0 || slotIndex >= static_cast<int>(boardCards.size()))
    {
        return nullptr;
    }

    return &boardCards[slotIndex];
}

const CardModel* GameScene::findBoardCardModel(int cardId) const
{
    const auto& boardCards = _gameController.getGameModel().getBoardCards();
    return findCardById(boardCards, cardId);
}

CardSprite* GameScene::findBoardCardSprite(int cardId) const
{
    if (_boardLayer == nullptr)
    {
        return nullptr;
    }

    return dynamic_cast<CardSprite*>(_boardLayer->getChildByTag(cardId + 1));
}

Vec2 GameScene::getBoardCardWorldPosition(int cardId) const
{
    CardSprite* boardCardSprite = findBoardCardSprite(cardId);
    if (boardCardSprite != nullptr)
    {
        return boardCardSprite->getParent()->convertToWorldSpace(boardCardSprite->getPosition());
    }

    const auto& boardCards = _gameController.getGameModel().getBoardCards();
    for (int slotIndex = 0; slotIndex < static_cast<int>(boardCards.size()); ++slotIndex)
    {
        if (boardCards[slotIndex].getCardId() == cardId && _boardLayer != nullptr)
        {
            return _boardLayer->convertToWorldSpace(kTriPeaksLayout[slotIndex].position);
        }
    }

    return Vec2::ZERO;
}
