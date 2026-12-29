# UI regression harness

Runtime-agnostic regression tests for the UI widget layer, meant to catch
regressions while game scripts move from the Python runtime to the .NET one.

## How it works

```
fixture (Python or C#)  ->  wndMgr module  ->  native CWindowManager tree
                                                    |
                                          UiSnapshot.h (canonical JSON)
                                                    |
                                          golden/ui/<fixture>.json
```

The snapshot is taken from the **native** widget state, not from the script
object, so the same fixture produces the same JSON whichever runtime created
the widgets. Both runtimes are checked against the same goldens.

## Files

| Path | Role |
|---|---|
| `src/bindings/tests/fixtures/ui/*.py` | synthetic Python fixtures |
| `src/bindings/tests/golden/ui/*.json` | committed snapshots (one per fixture) |
| `src/bindings/tests/support/UiSnapshot.h` | window-tree serializer (canonical JSON) |
| `src/bindings/tests/test_ui_regression.cpp` | Python harness (`--update`, `--fixtures`, `--golden`) |
| `src/bindings/tests/test_ui_regression_dotnet.cpp` | .NET parity harness (same goldens) |
| `neoeter-dotnet/managed/tests/Neoeter.Scripting.UiFixtures` | C# counterparts of the fixtures |

Snapshot fields: `type` (via `dynamic_cast`), `name`, `x`, `y`, `width`,
`height`, `show`, `flags`, `hAlign`, `vAlign`, `parent`, `children`, plus
`text` (CTextLine), `number` (CNumberLine), `slots` (CSlotWindow), `gridX`/
`gridY` (CGridSlotWindow). One line per window, depth-first in layer order.

Read-only accessors added for the snapshot: `CWindow::GetFlag`,
`GetHorizontalAlign`, `GetVerticalAlign`, `GetParentWindow`, `GetChildren`,
`CNumberLine::GetNumber`, `CGridSlotWindow::GetGridXCount`/`GetGridYCount`,
`CWindowManager::GetLayerWindowList`/`GetRootWindow`.

## Running

Python harness (devkit image, no .NET needed):

```bash
./src/bindings/tests/test_ui_regression            # compare against goldens
./src/bindings/tests/test_ui_regression --update   # regenerate goldens
```

.NET parity harness (needs the .NET 10 SDK and a build that includes
`neoeter-dotnet`):

```bash
DOTNET_ROOT=<sdk> ./src/bindings/tests/test_ui_regression_dotnet \
    <build>/dotnet \
    <build>/src/dotnet-host/tests/uifixtures/Neoeter.Scripting.UiFixtures.dll \
    <source>/neoeter-python/src/bindings/tests/golden/ui
```

ctest entries: `ui_regression` and (when `neoeter_dotnet_host` is a target)
`ui_regression_dotnet`.

## Verified parity

5 fixtures (basic window, nesting, slot window, grid slot window, controls)
pass through both the CPython runtime and the .NET 10 CoreCLR runtime against
the same goldens.

## Limitations

- The snapshot covers widget state, not pixels: fonts, textures, animations
  and draw order are not compared.
- Fixtures are synthetic (no game assets) and the C# fixture list mirrors the
  Python ones by hand; a new fixture needs both sides.
- No event dispatch yet (clicks, hover, drag, keyboard): only construction and
  property changes are exercised.
- `CWindowManager` is a singleton: one manager per process, fixtures run
  sequentially and destroy the windows they created between fixtures.
- Exact JSON comparison (no tolerance); the layer set is fixed by the manager.

## Extending

1. Add `fixtures/ui/<name>.py` and the matching C# fixture in
   `Neoeter.Scripting.UiFixtures/Program.cs` (same widget calls).
2. Run `test_ui_regression --update` to write `golden/ui/<name>.json`.
3. Run both harnesses; both must pass.
4. New state to compare: add a field to `WindowJson` in `UiSnapshot.h` and
   regenerate the goldens.
5. Event coverage: call the `wndMgr` event entry points from the fixture
   (e.g. `OnMouseOverIn`, `OnRender`) and snapshot the resulting state.
