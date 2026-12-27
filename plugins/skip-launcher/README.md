
# Skip Launcher

Fully removes the startup launcher from the game and directly skips to the home screen.

![Launcher](readme-res/launcher.png)

You can still customize screen resolution and fullscreen mode via plugin configuration file.

# Configuration

> [!TIP]
> Recommended to install the [`BepInEx.ConfigurationManager`](https://github.com/BepInEx/BepInEx.ConfigurationManager)
> plugin to modify configuration in-game by pressing `F1` key.

| Setting            | Type   | Default                  | Description                                                                                                |
| ------------------ | ------ | ------------------------ | ---------------------------------------------------------------------------------------------------------- |
| `Enable`           | `bool` | `true`                   | Enables the plugin                                                                                         |
| `ResolutionWidth`  | `int`  | (previously saved value) | Screen width applied at startup. Invalid screen resolutions will auto-reset to current monitor resolution  |
| `ResolutionHeight` | `int`  | (previously saved value) | Screen height applied at startup. Invalid screen resolutions will auto-reset to current monitor resolution |
| `Fullscreen`       | `bool` | (previously saved value) | Fullscreen mode applied at startup                                                                         |

When fullscreen is enabled on Windows, the home screen opens in a small window if Dig or Die starts in the background. Fullscreen applies automatically once the game gains focus.

If an older build gets stuck in an off-center borderless window, focus Dig or Die and press **Alt+Enter** to switch to windowed mode, then press **Alt+Enter** again to restore fullscreen.
