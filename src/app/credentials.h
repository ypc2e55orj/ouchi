#pragma once
#include "remo/api.h"

namespace ouchi {
Text readStoredToken();
bool storeToken(Text const& token);
bool deleteStoredToken();
} // namespace ouchi
