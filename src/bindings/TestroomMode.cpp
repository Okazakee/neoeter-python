#include <Neoeter/Python/Bindings/TestroomMode.h>

#include <atomic>

namespace
{
	// 0 = not initialized yet (the default is OFF), 1 = frozen off, 2 = frozen on.
	std::atomic<int> gs_frozenMode(0);
}

bool TestroomMode_Initialize(bool enabled)
{
	int expected = 0;
	const int wanted = enabled ? 2 : 1;
	// Frozen at the first call: a later call can only read the stored value.
	gs_frozenMode.compare_exchange_strong(expected, wanted);
	return gs_frozenMode.load() == 2;
}

bool TestroomMode_IsEnabled()
{
	return gs_frozenMode.load() == 2;
}
