## What does this change?

Describe the change and why it is needed.

Closes #

## How was it tested?

- [ ] `make` passes
- [ ] `make test` passes
- [ ] I ran `./dynfetch` or `./dynfetch --help` to check the result
- [ ] Documentation only change, no build needed

## Checklist

- [ ] One focused change
- [ ] Docs updated if options or behaviour changed
- [ ] No unrelated files included

## Animation changes

If this pull request adds or changes an animation, please work through this checklist and delete this section if it does not apply.

### Artwork

- [ ] Confirm that every frame uses the same width and height, so the artwork does not jump between frames.
- [ ] Check the frame order. Reading the frames top to bottom should match the intended motion.
- [ ] Look for stray spaces, broken box drawing characters, or characters that render wider than expected.
- [ ] If the animation loops, make sure the last frame leads back into the first one without a visible jump.

### Colours

- [ ] Note any colours the animation assumes, and check how it looks on both dark and light terminal backgrounds.
- [ ] Check that the animation is still readable with colours disabled or in a terminal with limited colour support.

### Terminal size

- [ ] Try a narrow terminal window. The animation should not wrap into a broken layout or push the fetch output off screen.
- [ ] Try a wide terminal too, and check the spacing next to the system information.

### Timing

- [ ] Watch a full loop and confirm the frame timing feels steady, with no frame shown much longer than the others unless that is intentional.
- [ ] Check that the animation stops cleanly when the program exits, leaving the cursor and prompt in a sensible place.

### Review

- [ ] Mention in the pull request which terminals you tested in, and include a screenshot or short recording if you can.
- [ ] If you could not test on a particular system, say so, so a reviewer can check it there.
