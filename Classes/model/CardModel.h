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

#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include <string>
#include <vector>

class CardModel
{
public:
    enum class CardState
    {
        FaceDown = 0,
        FaceUp = 1,
        Removed = 2,
    };

    enum class Suit
    {
        Spade = 0,
        Heart = 1,
        Club = 2,
        Diamond = 3,
    };

    CardModel()
    : _cardId(0)
    , _state(CardState::FaceUp)
    {
    }

    CardModel(int cardId, bool faceUp)
    : _cardId(normalizeCardId(cardId))
    , _state(faceUp ? CardState::FaceUp : CardState::FaceDown)
    {
    }

    static CardModel create(int cardId, bool faceUp = true)
    {
        return CardModel(cardId, faceUp);
    }

    int getCardId() const
    {
        return _cardId;
    }

    int getRankValue() const
    {
        return (_cardId % 13) + 1;
    }

    Suit getSuit() const
    {
        return static_cast<Suit>(_cardId / 13);
    }

    CardState getState() const
    {
        return _state;
    }

    void setState(CardState state)
    {
        _state = state;
    }

    bool isFaceUp() const
    {
        return _state == CardState::FaceUp;
    }

    bool isRemoved() const
    {
        return _state == CardState::Removed;
    }

    void setFaceUp(bool faceUp)
    {
        _state = faceUp ? CardState::FaceUp : CardState::FaceDown;
    }

    const std::vector<int>& getBlockers() const
    {
        return _blockers;
    }

    void setBlockers(const std::vector<int>& blockers)
    {
        _blockers = blockers;
    }

    bool isRedSuit() const
    {
        return getSuit() == Suit::Heart || getSuit() == Suit::Diamond;
    }

    std::string getSmallRankSpritePath() const
    {
        return "number/small_" + getColorPrefix() + "_" + getRankToken() + ".png";
    }

    std::string getBigRankSpritePath() const
    {
        return "number/big_" + getColorPrefix() + "_" + getRankToken() + ".png";
    }

    std::string getSuitSpritePath() const
    {
        switch (getSuit())
        {
        case Suit::Spade:
            return "suits/spade.png";
        case Suit::Heart:
            return "suits/heart.png";
        case Suit::Club:
            return "suits/club.png";
        case Suit::Diamond:
            return "suits/diamond.png";
        }

        return "suits/spade.png";
    }

private:
    static int normalizeCardId(int cardId)
    {
        const int deckSize = 52;
        const int normalized = cardId % deckSize;
        return normalized < 0 ? normalized + deckSize : normalized;
    }

    std::string getColorPrefix() const
    {
        return isRedSuit() ? "red" : "black";
    }

    std::string getRankToken() const
    {
        switch (getRankValue())
        {
        case 1:
            return "A";
        case 11:
            return "J";
        case 12:
            return "Q";
        case 13:
            return "K";
        default:
            return std::to_string(getRankValue());
        }
    }

    int _cardId;
    CardState _state;
    std::vector<int> _blockers;
};

#endif // __CARD_MODEL_H__
