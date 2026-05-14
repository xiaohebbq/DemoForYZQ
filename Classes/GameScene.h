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

#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include <vector>

#include "controller/GameController.h"
#include "cocos2d.h"

class CardSprite;
class PileLayer;

class GameScene : public cocos2d::Scene
{
public:
    static constexpr float DESIGN_WIDTH = 1080.0f;
    static constexpr float DESIGN_HEIGHT = 2080.0f;
    static constexpr float STOCK_AREA_HEIGHT = 580.0f;
    static constexpr float MAIN_AREA_BOTTOM = STOCK_AREA_HEIGHT;
    static constexpr float MAIN_AREA_HEIGHT = 1500.0f;
    static constexpr float PILE_PANEL_WIDTH = 720.0f;
    static constexpr float PILE_PANEL_HEIGHT = 290.0f;
    static constexpr float PILE_PANEL_BOTTOM = 145.0f;

    static cocos2d::Scene* createScene();

    virtual bool init();
    virtual void update(float delta) override;

    CREATE_FUNC(GameScene);

private:
    void createFloatingNotice();
    void updateFloatingNotice(float delta);
    void preloadSoundEffects();
    void startInitialDealAnimation();
    void buildBoardCardViews(const std::vector<int>& flipToFaceUpIds = {}, const std::vector<int>& flipToFaceDownIds = {});
    void refreshGameView(const std::vector<int>& flipToFaceUpIds = {}, const std::vector<int>& flipToFaceDownIds = {});
    void updateUndoButtonState();
    void updateResultEffects();
    void startWinFireworks();
    void stopWinFireworks();
    void spawnWinFireworkBurst();
    void handleBoardCardTapped(int cardId);
    void handleStockTapped();
    void handleUndoTapped();
    void handleUndoAllTapped();
    void animateBoardMatch(int cardId);
    void animateStockDraw();
    void animateUndo();
    void playBoardMatchFeedback();
    void resetMatchStreak();
    void restartGame();
    void showRulesPopup();
    void hideRulesPopup();
    void showResultPopup(bool didWin);
    void hideResultPopup();
    const CardModel* findBoardCardModelAtSlot(int slotIndex) const;
    const CardModel* findBoardCardModel(int cardId) const;
    CardSprite* findBoardCardSprite(int cardId) const;
    cocos2d::Vec2 getBoardCardWorldPosition(int cardId) const;

    GameController _gameController;
    cocos2d::Node* _boardLayer = nullptr;
    PileLayer* _pileLayer = nullptr;
    cocos2d::Node* _effectLayer = nullptr;
    cocos2d::Node* _resultPopup = nullptr;
    cocos2d::Node* _rulesPopup = nullptr;
    cocos2d::Label* _floatingNoticeLabel = nullptr;
    cocos2d::Vec2 _floatingNoticeVelocity = cocos2d::Vec2(138.0f, 112.0f);
    cocos2d::MenuItemSprite* _undoMenuItem = nullptr;
    cocos2d::MenuItemSprite* _undoAllMenuItem = nullptr;
    cocos2d::MenuItemSprite* _newGameMenuItem = nullptr;
    bool _isWinFireworksActive = false;
    bool _isAnimating = false;
    int _resultPopupType = 0;
    int _matchStreak = 0;
};

#endif // __GAME_SCENE_H__
