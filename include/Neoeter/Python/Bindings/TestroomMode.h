#pragma once

// E07 gating: testroom-only script entry points (wndMgr.Run* dispatch) are
// registered only when the mode was frozen ON at native startup.
//
// The native host reads its configuration once and passes the value here
// through TestroomMode_Initialize() BEFORE any module registration; the first
// call fixes the value for the lifetime of the process (frozen) and later
// calls are ignored. Standalone registration defaults to OFF. This library
// never reads the environment and exposes no script setter.

// Returns the frozen value. The first call fixes it, later calls only read it.
bool TestroomMode_Initialize(bool enabled);

bool TestroomMode_IsEnabled();
