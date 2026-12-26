# Animation review checklist

Use this checklist when adding or changing a dynfetch animation. It helps reviewers check the artwork, terminal behaviour, and system information together.

## Artwork

- Confirm that every frame uses the same width and alignment.
- Check that trailing spaces needed for alignment are preserved.
- Keep the animation readable at common terminal sizes.
- Note any colour or character set requirement.

## Playback

- Run the animation from start to finish without flicker or leftover characters.
- Check the frame timing on a slower terminal where possible.
- Confirm that interrupting the program restores the terminal state.
- Test with a narrow terminal and note how the output behaves.

## System information

- Confirm that labels and values stay aligned during animation.
- Check long host names, paths, and version strings for overflow.
- Note any field that depends on a specific distribution or tool.

## Review

- Include the terminal emulator, size, and distribution in the test notes.
- Attach a short recording or screenshot for visual changes.
- Confirm that presets and documentation name the animation consistently.
