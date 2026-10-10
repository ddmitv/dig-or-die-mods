#pragma once

#include <cstdint>
#include <vector>
#include "../types.hpp"

// NOLINTBEGIN(readability-identifier-naming)

namespace orig_dll {
    inline void (__cdecl* DllSetCallbacks)(DelegateCallbackDebug*, DelegateCallbackGetElecProd*);
    inline void (__cdecl* DllClose)();
    inline uint32_t (__cdecl* DllGetSaveOffset)(int32_t, int32_t);
    inline void (__cdecl* DllInit)(int);
    inline int (__cdecl* DllProcessElectricity)(CCell*, CItem_PluginData*, double, double);
    inline int (__cdecl* DllProcessForces)(CCell*, CItem_PluginData*, int*, int, float);
    inline int (__cdecl* DllProcessLightingSquare)(CCell*, CItem_PluginData*, int2, int2, float, RectInt, int, int);
    inline int (__cdecl* DllProcessWaterMT)(CCell*, CItem_PluginData*, double, double, int, int, int, float, int, float, float, int*, double*, double*, short*);
    inline void (__cdecl* DllResetSimu)(int2, float);
    inline int (__cdecl* GetBestSpawnPoint)(CCell*, const CItem_PluginData*, int2*);
    inline int (__cdecl* DebugLogFormat)(char*, const char*, ...);
    inline void (__cdecl* InitGridOrder)();
    inline void (__cdecl* PostProcessSimulation)(int*);
    inline bool (__cdecl* SunLampLightStep)(CCell*, const CItem_PluginData*, float, float);
    inline void (__cdecl* ProcessLightPropagation)(int, int, int, int);
    inline void (__cdecl* ProcessFluidSimulation)(int, int, int, int);
    inline void (__cdecl* ProcessWaterSeepage)(int, int);
    inline unsigned int (__stdcall* WorkerThread)(void*);
    inline void (__cdecl* UpdateCellPowerState)(CCell*, const CItem_PluginData*, int, int, uint32_t, const int&, int&);
    inline void (__cdecl* UpdateCellElectricity)(CCell*, const CItem_PluginData*, int, int, uint32_t, int&, int&);
    inline void (__cdecl* PropagateElectricity)(CCell*, const CItem_PluginData*, int, int);

    inline DelegateCallbackDebug** callbackDebug;
    inline DelegateCallbackGetElecProd** callbackGetElecProd;
    inline int2* gridSize;
    inline float* gridBorderNoCam;
    inline int** gridOrder;
    inline double* simuTime;
    inline double* simuDeltaTime;
    inline RainMode* rainMode;
    inline int* yRain;
    inline int* fastEvaporationYMax;
    inline float* cloudCenter;
    inline int* cloudRadius;
    inline int* fluidSimulationOffset;
    inline int* fluidSimulationIterations;
    inline float* lavaPressure;
    inline bool* waterSimulationDir;
    inline int* lastChangedCellPos;
    inline float* waterSpeed;
    inline double** infiltrationTimes;
    inline double** lavaMovingTimes;
    inline short** nbCellsUpdated;
    inline CCell** grid;
    inline CItem_PluginData** itemsData;
    inline RectInt* skipYMax;
    inline int* nbThreads;
    inline std::vector<short2>* elecProcessedCells;
    inline std::vector<short2>* elecPropagationQueue;
    inline char* formatBuffer;
    inline bool* elecAlgoState;
    inline ThreadData* threadData;
    inline HANDLE* threadEvents;

    inline void init_everything_from_base(const LibraryBase base) {
        DllSetCallbacks = base.proc_at(0x1250);
        DllClose = base.proc_at(0x13b0);
        DllGetSaveOffset = base.proc_at(0x1470);
        DllInit = base.proc_at(0x1270);
        DllProcessElectricity = base.proc_at(0x1cb0);
        DllProcessForces = base.proc_at(0x2240);
        DllProcessLightingSquare = base.proc_at(0x27f0);
        DllProcessWaterMT = base.proc_at(0x3a40);
        DllResetSimu = base.proc_at(0x1360);
        GetBestSpawnPoint = base.proc_at(0x14c0);
        DebugLogFormat = base.proc_at(0x1630);
        InitGridOrder = base.proc_at(0x1120);
        PostProcessSimulation = base.proc_at(0x54d0);
        SunLampLightStep = base.proc_at(0x2720);
        ProcessLightPropagation = base.proc_at(0x31a0);
        ProcessFluidSimulation = base.proc_at(0x3e00);
        ProcessWaterSeepage = base.proc_at(0x5150);
        WorkerThread = base.proc_at(0x1060);
        UpdateCellPowerState = base.proc_at(0x1750);
        UpdateCellElectricity = base.proc_at(0x1670);
        PropagateElectricity = base.proc_at(0x1860);

        callbackDebug = base.var_at(0x26548);
        callbackGetElecProd = base.var_at(0x2654c);
        gridSize = base.var_at(0x26550);
        gridBorderNoCam = base.var_at(0x26558);
        gridOrder = base.var_at(0x2655c);
        simuTime = base.var_at(0x26560);
        simuDeltaTime = base.var_at(0x26568);
        rainMode = base.var_at(0x26570);
        yRain = base.var_at(0x26574);
        fastEvaporationYMax = base.var_at(0x26578);
        cloudCenter = base.var_at(0x2657c);
        cloudRadius = base.var_at(0x26580);
        fluidSimulationOffset = base.var_at(0x26584);
        fluidSimulationIterations = base.var_at(0x26588);
        lavaPressure = base.var_at(0x2658c);
        waterSimulationDir = base.var_at(0x26590);
        lastChangedCellPos = base.var_at(0x26594);
        waterSpeed = base.var_at(0x26598);
        infiltrationTimes = base.var_at(0x2659c);
        lavaMovingTimes = base.var_at(0x265a0);
        nbCellsUpdated = base.var_at(0x265a4);
        grid = base.var_at(0x265a8);
        itemsData = base.var_at(0x265ac);
        skipYMax = base.var_at(0x265b0);
        nbThreads = base.var_at(0x2acc0);
        elecProcessedCells = base.var_at(0x2ad48);
        elecPropagationQueue = base.var_at(0x2ad54);
        formatBuffer = base.var_at(0x26340);
        elecAlgoState = base.var_at(0x26540);
        threadData = base.var_at(0x265c0);
        threadEvents = base.var_at(0x2acc0);
    }
}

// NOLINTEND(readability-identifier-naming)
