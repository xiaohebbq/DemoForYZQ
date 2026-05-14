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

#include "controller/GameController.h"

#include <algorithm>
#include <array>
#include <random>

#include "cocos2d.h"
#include "rules/MatchRule.h"

namespace
{
constexpr int kTriPeaksBoardCardCount = 28;

const std::array<std::vector<int>, kTriPeaksBoardCardCount> kTriPeaksBlockerSlots = {{
    {3, 4},
    {5, 6},
    {7, 8},
    {9, 10},
    {10, 11},
    {12, 13},
    {13, 14},
    {15, 16},
    {16, 17},
    {18, 19},
    {19, 20},
    {20, 21},
    {21, 22},
    {22, 23},
    {23, 24},
    {24, 25},
    {25, 26},
    {26, 27},
    {},
    {},
    {},
    {},
    {},
    {},
    {},
    {},
    {},
    {},
}};
}

void GameController::createDeck()
{
    _moveHistory.clear();

    auto& deck = _gameModel.getDeck();
    deck.clear();
    deck.reserve(52);

    const int ranksPerSuit = 13;

    for (int suitIndex = static_cast<int>(CardModel::Suit::Spade);
         suitIndex <= static_cast<int>(CardModel::Suit::Diamond);
         ++suitIndex)
    {
        for (int rankValue = 1; rankValue <= ranksPerSuit; ++rankValue)
        {
            const int cardId = suitIndex * ranksPerSuit + (rankValue - 1);
            deck.emplace_back(cardId, false);
        }
    }
}

void GameController::shuffleDeck()
{
    auto& deck = _gameModel.getDeck();
    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());
    std::shuffle(deck.begin(), deck.end(), generator);
}

void GameController::dealTriPeaksBoardCards()
{
    auto& boardCards = _gameModel.getBoardCards();
    boardCards.clear();

    const auto& deck = _gameModel.getDeck();
    if (deck.size() < kTriPeaksBoardCardCount)
    {
        return;
    }

    boardCards.reserve(kTriPeaksBoardCardCount);
    for (int slotIndex = 0; slotIndex < kTriPeaksBoardCardCount; ++slotIndex)
    {
        CardModel boardCard = deck[slotIndex];
        boardCard.setFaceUp(false);
        boardCards.push_back(boardCard);
    }

    for (int slotIndex = 0; slotIndex < kTriPeaksBoardCardCount; ++slotIndex)
    {
        std::vector<int> blockerCardIds;
        blockerCardIds.reserve(kTriPeaksBlockerSlots[slotIndex].size());
        for (int blockerSlotIndex : kTriPeaksBlockerSlots[slotIndex])
        {
            blockerCardIds.push_back(boardCards[blockerSlotIndex].getCardId());
        }
        boardCards[slotIndex].setBlockers(blockerCardIds);
    }

    refreshBoardCardStates();
}

void GameController::initializePiles()
{
    auto& stockCards = _gameModel.getStockCards();
    auto& wasteCards = _gameModel.getWasteCards();

    _moveHistory.clear();
    _gameModel.clearPiles();

    const auto& deck = _gameModel.getDeck();
    for (std::size_t deckIndex = kTriPeaksBoardCardCount; deckIndex < deck.size(); ++deckIndex)
    {
        CardModel stockCard = deck[deckIndex];
        stockCard.setFaceUp(false);
        stockCards.push_back(stockCard);
    }

    if (!stockCards.empty())
    {
        CardModel currentWasteCard = stockCards.back();
        stockCards.pop_back();
        currentWasteCard.setFaceUp(true);
        wasteCards.push_back(currentWasteCard);
        _gameModel.setCurrentWasteCardId(currentWasteCard.getCardId());
    }
}

void GameController::restartGame()
{
    createDeck();
    shuffleDeck();
    dealTriPeaksBoardCards();
    initializePiles();
}

bool GameController::onStockClicked()
{
    auto& stockCards = _gameModel.getStockCards();
    auto& wasteCards = _gameModel.getWasteCards();

    if (stockCards.empty())
    {
        return false;
    }

    recordMove(MoveRecord::MoveType::StockDraw, stockCards.back().getCardId());

    CardModel card = stockCards.back();
    stockCards.pop_back();
    card.setFaceUp(true);

    wasteCards.push_back(card);
    _gameModel.setCurrentWasteCardId(card.getCardId());

    if (isWin())
    {
        cocos2d::log("Game win.");
    }
    else if (isLose())
    {
        cocos2d::log("Game lose.");
    }

    return true;
}

bool GameController::onBoardCardClicked(int cardId)
{
    CardModel* card = findBoardCard(cardId);
    CardModel* waste = findCurrentWasteCard();

    if (card == nullptr || waste == nullptr)
    {
        return false;
    }

    if (!card->isFaceUp() || card->isRemoved())
    {
        return false;
    }

    if (!MatchRule::canMatch(card->getRankValue(), waste->getRankValue()))
    {
        return false;
    }

    recordMove(MoveRecord::MoveType::BoardMatch, cardId);

    CardModel matchedCard = *card;
    matchedCard.setFaceUp(true);

    card->setState(CardModel::CardState::Removed);
    _gameModel.getWasteCards().push_back(matchedCard);
    _gameModel.setCurrentWasteCardId(matchedCard.getCardId());

    refreshBoardCardStates();

    if (isWin())
    {
        cocos2d::log("Game win.");
    }
    else if (isLose())
    {
        cocos2d::log("Game lose.");
    }

    return true;
}

bool GameController::canPlayBoardCard(int cardId) const
{
    const CardModel* card = findBoardCard(cardId);
    const CardModel* waste = findCurrentWasteCard();
    if (card == nullptr || waste == nullptr)
    {
        return false;
    }

    if (!card->isFaceUp() || card->isRemoved())
    {
        return false;
    }

    return MatchRule::canMatch(card->getRankValue(), waste->getRankValue());
}

bool GameController::isWin() const
{
    const auto& boardCards = _gameModel.getBoardCards();
    if (boardCards.empty())
    {
        return false;
    }

    for (const auto& boardCard : boardCards)
    {
        if (!boardCard.isRemoved())
        {
            return false;
        }
    }

    return true;
}

bool GameController::isLose() const
{
    const auto& boardCards = _gameModel.getBoardCards();
    const auto& stockCards = _gameModel.getStockCards();
    const CardModel* currentWasteCard = findCurrentWasteCard();

    if (boardCards.empty() || isWin())
    {
        return false;
    }

    if (!stockCards.empty() || currentWasteCard == nullptr)
    {
        return false;
    }

    for (const auto& boardCard : boardCards)
    {
        if (!boardCard.isFaceUp() || boardCard.isRemoved())
        {
            continue;
        }

        if (MatchRule::canMatch(boardCard.getRankValue(), currentWasteCard->getRankValue()))
        {
            return false;
        }
    }

    return true;
}

bool GameController::canUndo() const
{
    return !_moveHistory.empty();
}

bool GameController::undoLastMove()
{
    if (_moveHistory.empty())
    {
        return false;
    }

    const MoveRecord moveRecord = _moveHistory.back();
    _moveHistory.pop_back();

    _gameModel.getBoardCards() = moveRecord.boardCardsBefore;
    _gameModel.getStockCards() = moveRecord.stockCardsBefore;
    _gameModel.getWasteCards() = moveRecord.wasteCardsBefore;
    _gameModel.setCurrentWasteCardId(moveRecord.currentWasteCardIdBefore);

    return true;
}

const MoveRecord* GameController::getLastMoveRecord() const
{
    return _moveHistory.empty() ? nullptr : &_moveHistory.back();
}

CardModel* GameController::findBoardCard(int cardId)
{
    auto& boardCards = _gameModel.getBoardCards();
    for (auto& boardCard : boardCards)
    {
        if (boardCard.getCardId() == cardId)
        {
            return &boardCard;
        }
    }

    return nullptr;
}

const CardModel* GameController::findBoardCard(int cardId) const
{
    const auto& boardCards = _gameModel.getBoardCards();
    for (const auto& boardCard : boardCards)
    {
        if (boardCard.getCardId() == cardId)
        {
            return &boardCard;
        }
    }

    return nullptr;
}

CardModel* GameController::findCurrentWasteCard()
{
    auto& wasteCards = _gameModel.getWasteCards();
    return wasteCards.empty() ? nullptr : &wasteCards.back();
}

const CardModel* GameController::findCurrentWasteCard() const
{
    const auto& wasteCards = _gameModel.getWasteCards();
    return wasteCards.empty() ? nullptr : &wasteCards.back();
}

void GameController::recordMove(MoveRecord::MoveType moveType, int sourceCardId)
{
    _moveHistory.emplace_back(
        moveType,
        sourceCardId,
        _gameModel.getBoardCards(),
        _gameModel.getStockCards(),
        _gameModel.getWasteCards(),
        _gameModel.getCurrentWasteCardId());
}

void GameController::refreshBoardCardStates()
{
    auto& boardCards = _gameModel.getBoardCards();
    for (auto& boardCard : boardCards)
    {
        if (boardCard.isRemoved())
        {
            continue;
        }

        bool hasBlockingCards = false;
        for (int blockerId : boardCard.getBlockers())
        {
            const CardModel* blockerCard = findBoardCard(blockerId);
            if (blockerCard != nullptr && !blockerCard->isRemoved())
            {
                hasBlockingCards = true;
                break;
            }
        }

        boardCard.setFaceUp(!hasBlockingCards);
    }
}
