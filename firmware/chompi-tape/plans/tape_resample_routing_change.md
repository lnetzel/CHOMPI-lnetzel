# Plan: Post-compressor resampling in CHOMPI-Tape

## Goal and approach

Record the existing stereo line output after master volume and the final output compressors when RESAMPLE is selected. Reuse the actual output samples and compressor instances; do not create a second compressor. Leave microphone and line-input recording, the looper recording path, and output processing unchanged. This replaces the need to route line output physically back into AUX for capturing the line-output signal.

## Checked in the code

- [`Engine::Process`](../code/src/DSPEngine.h#L410) renders voices, monitor and looper, applies effects, and copies the working stereo mix to the line output.
- [`Engine::Process` resample and write](../code/src/DSPEngine.h#L509) scales the headphone working mix by `resamp_env_`, copies it into `monitor`, updates the input meter, and writes `monitor` to the sample buffer before final gain and compression.
- [`Engine::Process` output stage](../code/src/DSPEngine.h#L548) applies smoothed master gain, distinct headphone/line gains (`0.2` and `0.3`), and four independent `ProcessComp` instances. The SHIFT + volume encoder controls `final_lim_target_` through [`MenuPage`](../code/src/MenuPage.h#L590).
- [`SetInputMonitor`](../code/src/DSPEngine.h#L578) and [`SetInputGain`](../code/src/DSPEngine.h#L1164) control the smoothed resample envelope. This scaling affects the headphone output and, in BOTH monitor mode, is copied to the line output; do not move or duplicate it. In HP and SEND_RET modes the line-output copy is made before this scaling.
- [`ApplyLineMonitor`](../code/src/DSPEngine.h#L380) applies AUX input gain and DC blocking. A digital line-output tap bypasses the physical output/input conversion and AUX input processing used by a cable loopback.
- [`RamBuffer::StereoWrite`](../code/src/RamBuffer.h#L103) accepts interleaved stereo frames, maintains buffer length, and respects capacity. Existing recording stops when the buffer is full.
- [`README.md`](../README.md#L65) documents resampling and reports very limited firmware memory headroom. [`code/tests/Makefile`](../code/tests/Makefile) currently tests trim logic, not the DSP engine.

## Steps

1. **Reroute sample-buffer recording** — in [`DSPEngine.h`](../code/src/DSPEngine.h), retain the current resample envelope, monitor-mode routing, output compressor calls, and all non-resample recording behavior. In RESAMPLE mode, write the processed line-output `out[2]` and `out[3]` samples after their existing `ProcessComp` calls, converting them with the existing `f2s16` path. Never process the output twice or write the same frame twice. Keep recording full-buffer stop behavior and block-boundary side effects intact.
2. **Preserve controls and meters** — keep the existing input envelope follower behavior unless testing establishes a necessary change; it currently reflects the pre-output headphone working mix, not necessarily the line signal or recorded level. Verify resampling with monitoring on/off, input gain changes and all three monitor modes; do not modify their existing audible routing. In particular, account for the resample envelope affecting line output in BOTH mode but not the line-output copy in HP or SEND_RET modes.
3. **Document behavior** — update [`README.md`](../README.md) to say sample-buffer resampling captures the post-master, post-compressor line-output digital signal, including its attenuation. Explain that master mute records silence, and playback goes through the master compressor again; looper and external-input recording remain unchanged. Note the differences from the physical line-to-AUX loopback and the monitor-mode-dependent resample gain.
4. **Verify** — add focused, practical regression coverage for post-compressor stereo line capture, master gain including zero, frame count/full-buffer stop, and unchanged MIC/LINE recording. Assert capture follows the actual line-output channels, including when headphone and line outputs differ. Use existing host-test facilities where possible; avoid an intrusive DSP refactor just to enable tests. Build the actual firmware with the project's pinned toolchain and compare SRAM/SRAM_EXEC use with the baseline. On hardware, compare the line output and captured playback at different compressor/master settings, including monitoring modes, and check for clicks, clipping, channel swaps, feedback, and audio dropouts. Compare against line-to-AUX recording while accounting for AUX gain, analog conversion, DC blocking, and routing differences; do not assume sample-identical results. Verify recording length and external-input/looper behavior.

## Risks and considerations

- This captures the digital line-output path, not a normalized copy: its `0.3` line gain and master-volume setting are baked in, so samples may be significantly quieter than before. Turning up the master during recording changes both loudness and compressor response.
- Resampling captures whatever is present in the line output while RESAMPLE is selected, which can differ from the headphone mix and from the mix routed to line while AUX is selected. The captured sample is compressed again on later playback.
- Unlike the physical loopback, the digital tap bypasses DAC/ADC conversion, analog cabling, AUX gain and AUX DC blocking. Input gain affects the line-output capture through the existing resample envelope only when the monitor mode routes that envelope to line output; it is not a general post-tap recording gain.
- The final compressor runs even at a zero amount; its current algorithm is not a bypass. No special-case bypass is proposed.
- The output compressors have state, so reuse the computed line-output samples, not another call to `ProcessComp`. Monitor and line routing must not accidentally change.
- Tight memory headroom and the real-time audio deadline require a firmware build and hardware verification before considering the change complete.
