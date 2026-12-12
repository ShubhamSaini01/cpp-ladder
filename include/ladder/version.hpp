#pragma once

namespace ladder {
// Bumped when a rung is finished; also proves the library links.
[[nodiscard]] const char* version() noexcept;
}  // namespace ladder
