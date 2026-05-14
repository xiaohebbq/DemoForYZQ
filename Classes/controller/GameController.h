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

#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include <vector>

#include "model/GameModel.h"
#include "model/MoveRecord.h"

class GameController
{
public:
    void createDeck();
    void shuffleDeck();
    void dealTriPeaksBoardCards();
    void initializePiles();
    void restartGame();
    bool onStockClicked();
    bool onBoardCardClicked(int cardId);
    bool canPlayBoardCard(int cardId) const;
    bool isWin() const;
    bool isLose() const;
    bool canUndo() const;
    bool undoLastMove();
    const MoveRecord* getLastMoveRecord() const;

    GameModel& getGameModel()
    {
        return _gameModel;
    }

    const GameModel& getGameModel() const
    {
        return _gameModel;
    }

private:
    CardModel* findBoardCard(int cardId);
    const CardModel* findBoardCard(int cardId) const;
    CardModel* findCurrentWasteCard();
    const CardModel* findCurrentWasteCard() const;
    void recordMove(MoveRecord::MoveType moveType, int sourceCardId);
    void refreshBoardCardStates();

    GameModel _gameModel;
    std::vector<MoveRecord> _moveHistory;
};

#endif // __GAME_CONTROLLER_H__
