# Input notes

The current prototype listens for **Shift + Right Mouse Button** (RMB), following the user's correction in the conversation. The later configuration message mentioned Shift + LMB, so confirm the intended binding before treating this as final.

## Current implementation status

- Registers an SKSE input event sink.
- Tracks Shift and detects a right-mouse-button press while Shift is held.
- Does not yet dispatch a combat request, play an animation, detect targets, deal damage, or apply Havok velocity.

## Important follow-up

The simple `shiftHeld_` boolean is only a starter implementation. It can become incorrect if both Shift keys are held and one is released. Before release, replace it with separate left/right Shift state flags and read the INI settings rather than hard-coding the binding.

The input callback should only enqueue a request. Actor lookup, animation triggering, hit detection, and physics work should be performed on a safe game-thread/task context.
