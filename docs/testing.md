# Local testing notes

The Windows Geode package and the portable tests check different things. Start with a single-player level that has room to climb, such as a wide wave corridor. Use your own keyboard binds for Jump. Here A and B stand for any two of them.

| Input | Expected with Jump Hold enabled |
| --- | --- |
| Hold A | One jump begins. The held-input indicator should light. |
| Add B without lifting A | The same hold continues. No second jump is sent. |
| Lift A while holding B | The wave keeps climbing under normal gravity. The held-input indicator should stay lit. |
| Lift B | The hold ends and the indicator returns to its idle color. |
| Start with B and repeat in reverse | The result should be symmetric. |
| Release both before pressing again | The wave descends for the real gap. A new press starts a new jump. |

Save **Enable Jump Hold** off in the mod settings, let go of all keys and repeat the sequence. Then enable it again. The next hold should use the saved setting without relaunching the game. Change a jump binding in GD to verify detection. Compare with Mega Hack and Click Between Frames enabled on your own setup.

## Scope of verification

The C++ tests verify overlapping presses, repeat suppression, ownership during setting changes, cancellation and the final key code delivered to the game. They cannot see the color drawn by a separate overlay.
