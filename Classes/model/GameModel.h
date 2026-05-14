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

#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include <vector>

#include "model/CardModel.h"

class GameModel
{
public:
    std::vector<CardModel>& getDeck()
    {
        return _deck;
    }

    const std::vector<CardModel>& getDeck() const
    {
        return _deck;
    }

    void clearDeck()
    {
        _deck.clear();
    }

    std::vector<CardModel>::size_type getDeckCount() const
    {
        return _deck.size();
    }

    std::vector<CardModel>& getBoardCards()
    {
        return _boardCards;
    }

    const std::vector<CardModel>& getBoardCards() const
    {
        return _boardCards;
    }

    void clearBoardCards()
    {
        _boardCards.clear();
    }

    std::vector<CardModel>& getStockCards()
    {
        return _stockCards;
    }

    const std::vector<CardModel>& getStockCards() const
    {
        return _stockCards;
    }

    std::vector<CardModel>& getWasteCards()
    {
        return _wasteCards;
    }

    const std::vector<CardModel>& getWasteCards() const
    {
        return _wasteCards;
    }

    void clearPiles()
    {
        _stockCards.clear();
        _wasteCards.clear();
        _currentWasteCardId = -1;
    }

    const CardModel* getCurrentWasteCard() const
    {
        return _wasteCards.empty() ? nullptr : &_wasteCards.back();
    }

    int getCurrentWasteCardId() const
    {
        return _currentWasteCardId;
    }

    void setCurrentWasteCardId(int cardId)
    {
        _currentWasteCardId = cardId;
    }

private:
    std::vector<CardModel> _deck;
    std::vector<CardModel> _boardCards;
    std::vector<CardModel> _stockCards;
    std::vector<CardModel> _wasteCards;
    int _currentWasteCardId = -1;
};

#endif // __GAME_MODEL_H__
