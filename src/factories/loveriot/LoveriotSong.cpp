#include "LoveriotSong.h"

#include "factories/loveriot/LoveriotSequenceFactory.h"
#include "Sequence.h"
#include "SequencePool.h"
#include "Song.h"

void addLoveriotSong(SequencePool& pool)
{
    using Builder = Sequence (*)();

    Song song("Loveriot", 9);
    const Builder sequences[] = {
        LoveriotSequenceFactory::loveriotIntro,
        LoveriotSequenceFactory::loveriotFirstDrop,
        LoveriotSequenceFactory::loveriotClimaxA,
        LoveriotSequenceFactory::loveriotDiscoPart,
        LoveriotSequenceFactory::loveriotFinalDrop,
        LoveriotSequenceFactory::loveriotClimaxB,
        LoveriotSequenceFactory::loveriotEnd,
    };

    for (Builder builder : sequences) {
        song.add(builder());
    }

    pool.add(std::move(song));
}
