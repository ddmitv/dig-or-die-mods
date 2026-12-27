using BepInEx;
using HarmonyLib;
using DODModAPI.Extensions;
using System;
using System.Collections;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Reflection.Emit;
using System.Runtime.InteropServices;
using UnityEngine;
using DODModAPI;

[BepInPlugin("skip-launcher", ThisPluginInfo.Name, ThisPluginInfo.Version)]
[BepInDependency(DODModAPIPlugin.GUID)]
public class SkipLauncher : BaseUnityPlugin {
    private const float FullscreenFocusTime = 0.2f;
    private static int resolutionWidth;
    private static int resolutionHeight;
    private static bool isFullscreen;
    private static bool applyingStartupSettings;
    private static bool startupFullscreenPending;

    [DllImport("user32.dll")]
    private static extern IntPtr GetForegroundWindow();

    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(IntPtr window, out int processId);

    private void Awake() {
        var configEnable = Config.Bind<bool>(section: "General", key: "Enable",
            defaultValue: true, description: "Enables the plugin"
        );
        var configResolutionWidth = Config.Bind<int>(section: "Startup", key: "ResolutionWidth",
            defaultValue: SDataOptions.ResX.Value, description: "Screen width applied at startup. Invalid screen resolutions will auto-reset to current monitor resolution"
        );
        resolutionWidth = configResolutionWidth.Value;
        var configResolutionHeight = Config.Bind<int>(section: "Startup", key: "ResolutionHeight",
            defaultValue: SDataOptions.ResY.Value, description: "Screen height applied at startup. Invalid screen resolutions auto-reset to current monitor resolution"
        );
        resolutionHeight = configResolutionHeight.Value;
        isFullscreen = Config.Bind<bool>(section: "Startup", key: "Fullscreen",
            defaultValue: SDataOptions.Fullscreen.Value, description: "Fullscreen mode applied at startup"
        ).Value;

        if (!Screen.resolutions.Any(res => res.width == resolutionWidth && res.height == resolutionHeight)) {
            var currScreenRes = Screen.currentResolution;

            Logger.LogWarning($"Invalid screen resolution: {resolutionWidth}x{resolutionHeight}; resetting to {currScreenRes.width}x{currScreenRes.height}");

            configResolutionWidth.Value = currScreenRes.width;
            configResolutionHeight.Value = currScreenRes.height;
            resolutionWidth = currScreenRes.width;
            resolutionHeight = currScreenRes.height;
        }

        if (!configEnable.Value) { return; }

        var harmony = new Harmony(Info.Metadata.GUID);
        harmony.PatchAll(typeof(SkipLauncher));
    }

    [HarmonyTranspiler]
    [HarmonyPatch(typeof(SMain), nameof(SMain.InitApp))]
    private static IEnumerable<CodeInstruction> SMain_InitApp(IEnumerable<CodeInstruction> instructions, ILGenerator generator) {
        static void OnScreenLauncherActivate() {
            SDataOptions.ResX.Value = resolutionWidth;
            SDataOptions.ResY.Value = resolutionHeight;
            SDataOptions.Fullscreen.Value = isFullscreen;

            applyingStartupSettings = true;
            try {
                SScreenOptions.Inst.SetDisplayParams();
            } finally {
                applyingStartupSettings = false;
            }
            SScreenHome.Inst.Activate();
        }
        return new CodeCursor(instructions, generator)
            .MoveToEnd()
            .FindPrevious(
                new(OpCodes.Call, typeof(SSingletonScreen<SScreenLauncher>).Method("get_Inst")),
                new(OpCodes.Ldc_I4_0),
                new(OpCodes.Callvirt, typeof(SScreen).Method("Activate")))
            .Replace(Transpilers.EmitDelegate(OnScreenLauncherActivate), out _)
            .Remove(2)
            .Finish();
    }

    [HarmonyTranspiler]
    [HarmonyPatch(typeof(SScreenOptions), nameof(SScreenOptions.SetDisplayParams))]
    private static IEnumerable<CodeInstruction> SScreenOptions_SetDisplayParams(IEnumerable<CodeInstruction> instructions, ILGenerator generator) {
        static void SetResolution(int width, int height, bool fullscreen) {
            if (applyingStartupSettings && fullscreen && Application.platform == RuntimePlatform.WindowsPlayer) {
                startupFullscreenPending = true;
                SMain.Inst.StartCoroutine(ApplyFullscreenWhenFocused(width, height));
                return;
            }

            // A display change from Options takes precedence over the pending startup request.
            startupFullscreenPending = false;
            Screen.SetResolution(width, height, fullscreen);
        }
        return new CodeCursor(instructions, generator)
            .FindNext(new CodeInstruction(OpCodes.Call, typeof(Screen).Method<int, int, bool>(nameof(Screen.SetResolution))))
            .Replace(Transpilers.EmitDelegate(SetResolution), out _)
            .Finish();
    }

    private static IEnumerator ApplyFullscreenWhenFocused(int width, int height) {
        int gameProcessId;
        using (var process = Process.GetCurrentProcess()) {
            gameProcessId = process.Id;
        }

        // Unity 5.4 can leave fullscreen at the launcher position if focus changes during the switch.
        float? focusedSince = null;
        yield return null;
        while (startupFullscreenPending) {
            float now = Time.realtimeSinceStartup;
            GetWindowThreadProcessId(GetForegroundWindow(), out int foregroundProcessId);
            if (foregroundProcessId != gameProcessId) {
                focusedSince = null;
            } else {
                focusedSince ??= now;
                if (now - focusedSince.Value >= FullscreenFocusTime) {
                    startupFullscreenPending = false;
                    Screen.SetResolution(width, height, fullscreen: true);
                    yield break;
                }
            }

            yield return null;
        }
    }
}
