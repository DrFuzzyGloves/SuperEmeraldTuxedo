#include "global.h"
#include "match_call.h"
#include "string_util.h"
#include "test/test.h"

TEST("SE Match Call: dialogue colors do not leak into the phone palette")
{
    u8 text[] = _("{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Wally:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hello!\p"
                  "{COLOR RED}{HIGHLIGHT WHITE}{SHADOW LIGHT_RED}Call me{PAUSE 12}\n"
                  "{COLOR_HIGHLIGHT_SHADOW RED WHITE LIGHT_RED}anytime!");
    const u8 expected[] = _("Wally: Hello!\pCall me{PAUSE 12}\nanytime!");

    StripMatchCallColorCodes(text);
    EXPECT_EQ(StringCompare(text, expected), 0);
}
