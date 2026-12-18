An IDE for my  new programming language.

First step is getting the text editor working.

Currently the window opens, it's sized correctly, and it closes on ESC keydown. It uses BitBlt to paint a bitmap onto the screen, and the details for that and input are handled to be future-proof. It now changes colour based on key presses.

Next step is to finish the first part of the font packer which prepares an image font from .tga files, and enable the text editor to use this font by default if no settings file is found.
