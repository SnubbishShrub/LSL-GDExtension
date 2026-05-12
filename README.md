# LSL-GDExtension
Hello! This is a GDExtension meant to integrate with the [Lab Streaming Layer API](https://github.com/sccn/liblsl).

This is a project very much in its infancy: it's derived from work done during the [2026 BCI Game Jam](https://bci.games/jams/2026). There, it was used for the purpose of gaming using an EEG headset, though I thought that a more general purpose extension for LSL might prove useful. True to its original purpose, it's also intended to be used in a separate [BCI Gaming GDExtension](https://github.com/SnubbishShrub/BCIGaming-GDExtension).

## Using The Extension
1. Download the latest release
2. Place the contents of the add-ons folder within your godot project.

No documentation yet, though looking at the [LSL Documentation](https://labstreaminglayer.readthedocs.io/) should provide some context.

Right now, there are only nodes to send and receive LSL samples: very barebones and messy. The next step is to hopefully make it possible to call LSL functions through GDScript and clean up things from there.

## Work In-Progress, more to come
