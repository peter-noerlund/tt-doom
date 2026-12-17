#pragma once

void imp_print(const char* string);

#ifdef TT_ENABLE_DEBUG
#define TT_DEBUG(str)	imp_print(str)
#else // TT_ENABLE_DEBUG
#define TT_DEBUG(str)
#endif // TT_ENABLE_DEBUG




