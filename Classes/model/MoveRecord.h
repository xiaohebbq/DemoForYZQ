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

#ifndef __MOVE_RECORD_H__
#define __MOVE_RECORD_H__

#include <vector>

#include "model/CardModel.h"

class MoveRecord
{
public:
    enum class MoveType
    {
        BoardMatch = 0,
        StockDraw = 1,
    };

    MoveRecord() = default;

    MoveRecord(MoveType moveType,
               int sourceCardId,
               const std::vector<CardModel>& boardCards,
               const std::vector<CardModel>& stockCards,
               const std::vector<CardModel>& wasteCards,
               int currentWasteCardId)
    : type(moveType)
    , sourceCardId(sourceCardId)
    , boardCardsBefore(boardCards)
    , stockCardsBefore(stockCards)
    , wasteCardsBefore(wasteCards)
    , currentWasteCardIdBefore(currentWasteCardId)
    {
    }

    MoveType type = MoveType::StockDraw;
    int sourceCardId = -1;
    std::vector<CardModel> boardCardsBefore;
    std::vector<CardModel> stockCardsBefore;
    std::vector<CardModel> wasteCardsBefore;
    int currentWasteCardIdBefore = -1;
};

#endif // __MOVE_RECORD_H__
