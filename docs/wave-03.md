# Wave 03 – X11 input and interoperability
Base: ed4035a24b0467c835ae506967c1d048aa2b442e (merged PR #1). No existing CI failures.

## Implementation
- Manage focus on map, click and removal. Respect WM_HINTS InputHint and send WM_TAKE_FOCUS to cooperating clients. Track active window, raise it, and replay unmodified clicks with a synchronous passive grab.
- Alt+Tab cycles managed clients; Alt+1..4 selects layouts; Alt+F4 sends WM_DELETE_WINDOW only when advertised. No forced process termination.
- In floating mode Alt+Button1 moves and Alt+Button3 resizes, bounded to X11 coordinate/dimension ranges. Caps/Num Lock variants are registered at startup.
- Advertise _NET_SUPPORTED, _NET_SUPPORTING_WM_CHECK, _NET_WM_NAME, _NET_CLIENT_LIST and _NET_ACTIVE_WINDOW. Only pager-style activation requests (source 2) are acted upon; source is a hint, not authentication.
- Regression keeps all Wave 02 tests; xdotool adds isolated Xvfb input and geometry checks. No real desktop replacement.

## Acceptance and gaps
New tests NOT_RUN at authoring; confirm exact new commit in CI. The test checks input focus, click-to-focus, active/client list, shortcuts, drag geometry, cooperative close and fallback. It does not prove click delivery to an application, all keyboard mappings, WM_TAKE_FOCUS-only clients, or adversarial EWMH events.
This is partial ICCCM/EWMH: no WM selection ownership, WM_STATE, complete timestamps/focus negotiation, size-hint constraints, workspace protocol, dynamic keymap refresh, client-list stacking, or cleanup on normal session exit. Full production acceptance remains open. Tiling-to-floating does not restore prior geometry. No Wayland compositor change. 
## Rollback
Close the draft PR or revert its commit; main is unchanged by this wave. Test in nested X only.

## Follow-up and evidence
The original Wave 03 input regression passed in run 49736661333 at bd0be22f8c6cea8dda961842d6373b0790b8660f. Source review showed programmatic focus could send CurrentTime to WM_TAKE_FOCUS clients; the follow-up requests an X server PropertyNotify timestamp instead. The direct protocol fixture checks nonzero timestamp, client-managed input focus, actual click delivery and survival of Alt+F4 without WM_DELETE_WINDOW. New test execution remains pending at authoring. No full ICCCM/EWMH compliance claim; dynamic keymap, timestamp policy for external activation, workspaces, stacking metadata and exit cleanup remain open.
