#pragma once

#include "Sequence.h"

class LoveriotSequenceFactory
{
public:
    static Sequence loveriotIntro();
    static Sequence loveriotFirstDrop();
    static Sequence loveriotClimaxA();
    static Sequence loveriotDiscoPart();
    static Sequence loveriotFinalDrop();
    static Sequence loveriotClimaxB();
    static Sequence loveriotEnd();

    static Sequence loveriotFull();
};
