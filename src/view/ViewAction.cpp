#include "ViewAction.h"

#include <cstring>

namespace GigaSeq
{
    void ViewAction::setText(const char *src)
    {
        if (!src)
        {
            text[0] = '\0';
            return;
        }
        std::strncpy(text, src, sizeof(text) - 1);
        text[sizeof(text) - 1] = '\0';
    }

} // namespace GigaSeq
