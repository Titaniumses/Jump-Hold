# Test Jump Hold in Geometry Dash

Use a single-player wave section with room to climb under normal gravity. Choose any two keyboard keys configured for jump in **Settings → Keys**.

If you use Mega Hack, enable its CPS display and let the previous clicks age out. Press the second key within roughly a quarter second of the first, so both presses fit inside the counter's window.

| Input | Wave | Mega Hack CPS check |
| --- | --- | --- |
| Hold the first key | Starts climbing | Shows one click and turns green |
| Press the second key while still holding the first | Keeps climbing | Shows two clicks and stays green |
| Release the first key while holding the second | Keeps climbing | Stays green |
| Release the last key | Starts descending | Returns to the idle color |

Repeat in the opposite order. Then release all jump keys briefly before pressing again to confirm that a real gap still ends the hold.

Switch **Enable Jump Hold** off, save the setting and repeat with a fresh hold. Restore the switch and rebind one jump key in Geometry Dash to check that the mod picks up the new binding.

## What the tests cover

The automated tests verify overlapping presses, auto-repeat suppression, the original jump action, ownership across toggle changes, and a single release when the last key comes up. They cannot read the Mega Hack overlay. The CPS column is the expected result for a separate in-game check.
