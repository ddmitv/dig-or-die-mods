#include <cstdio>
#include <cwchar>
#include <memory>
#include <random>
#include <numeric>
#include <chrono>

#include "../types.hpp"
#include "../vars.hpp"

#include "utils.hpp"
#include "orig_dll.hpp"

extern "C" {
    int DllProcessForces(CCell* grid, CItem_PluginData* itemsData, int* cellsWithForces, int nbCells, float weightMult);
    void DllSetCallbacks(DelegateCallbackDebug* fp1, DelegateCallbackGetElecProd* fp2);
    void DllResetSimu(int2 gs, float gridBorderNoCam);
}

static void __cdecl DummyDebug(const char* msg) {}
static int  __cdecl DummyGetElecProd(int x, int y) { return 0; }

static std::vector<CItem_PluginData> MakeItemPluginData(std::mt19937& rng) {
    const uint32_t itemCount = RandomInt(rng, 1u, 200u);

    std::vector<CItem_PluginData> items(itemCount);
    for (size_t i = 1; i < itemCount; ++i) {
        items[i].m_isBlock = RandomInt(rng, 0, 1);
        items[i].m_isBlockDoor = RandomInt(rng, 0, 1);
        items[i].m_isReceivingForces = RandomInt(rng, 0, 1);
        items[i].m_weight = RandomFloat(rng, 0.f, 1000.f);
    }
    return items;
}

static std::vector<CCell> MakeGrid(const uint32_t width, const uint32_t height, const uint32_t itemCount, std::mt19937& rng) {
    std::vector<CCell> grid(width * height);

    for (CCell& c : grid) {
        c.m_flags = static_cast<CCell_Flag>(RandomInt<uint32_t>(rng));
        c.m_contentId = RandomInt<uint16_t>(rng, 0, itemCount - 1);
        c.m_forceX = RandomInt<int16_t>(rng);
        c.m_forceY = RandomInt<int16_t>(rng);
        c.m_water = RandomFloat(rng, 0.f, 1000.f);
        c.m_light.r = RandomInt<uint8_t>(rng);
        c.m_light.g = RandomInt<uint8_t>(rng);
        c.m_light.b = RandomInt<uint8_t>(rng);
        c.m_temp = c.m_light;
    }
    return grid;
}

static std::vector<int> MakeCellsWithForces(const uint32_t width, const uint32_t height, std::mt19937& rng) {
    std::vector<int> cellsWithForces;
    cellsWithForces.reserve(width * height);
    for (uint32_t x = 1; x < width - 1; ++x) {
        for (uint32_t y = 1; y < height - 1; ++y) {
            cellsWithForces.push_back(x * height + y);
        }
    }
    std::shuffle(cellsWithForces.begin(), cellsWithForces.end(), rng);
    cellsWithForces.erase(cellsWithForces.end() - width * height / 16u, cellsWithForces.end());
    return cellsWithForces;
}

static bool CheckGrid(const std::vector<CCell>& a, const std::vector<CCell>& b, const uint32_t w, const uint32_t h) {
    if (a.size() != b.size()) {
        return false;
    }
    if (std::memcmp(a.data(), b.data(), sizeof(CCell) * a.size()) == 0) {
        return true;
    }
    const auto printCell = [](const char* label, const CCell& c) {
        std::printf("    %s: flags=%08X contentId=%hu hp=%hu forceX=%hd forceY=%hd water=%f\n", label, c.m_flags, c.m_contentId, c.m_contentHP, c.m_forceX, c.m_forceY, c.m_water);
    };
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::memcmp(&a[i], &b[i], sizeof(CCell)) != 0) {
            std::printf("First mismatch at idx=%zu (x=%u, y=%u)\n", i, i / h, i % h);
            printCell("original", a[i]);
            printCell("decompiled", b[i]);
            return false;
        }
    }
    return true;
}

int wmain(const int argc, const wchar_t* const* argv) {
    if (argc < 2) {
        (void)std::fputs("Provide path to the original DigOrDie.dll", stderr);
        return 1;
    }
    const LibraryHandle digOrDieDllHandle = ::LoadLibraryW(argv[1]);
    if (digOrDieDllHandle == nullptr) {
        return PrintLastWinapiErr(L"LoadLibrary for DigOrDie.dll");
    }
    orig_dll::init_everything_from_base(LibraryBase(digOrDieDllHandle));

    orig_dll::DllSetCallbacks(&DummyDebug, &DummyGetElecProd);
    DllSetCallbacks(&DummyDebug, &DummyGetElecProd);

    constexpr uint32_t iterations = 20;

    std::mt19937 rng(0x63628945);
    const auto startTime = std::chrono::steady_clock::now();

    for (uint32_t iter = 0; iter < iterations; ++iter) {
        const uint32_t width = RandomInt(rng, 3u, 2000u);
        const uint32_t height = RandomInt(rng, 3u, 2000u);

        std::vector<CItem_PluginData> items = MakeItemPluginData(rng);
        const std::vector<CCell> grid = MakeGrid(width, height, items.size(), rng);
        std::vector<int> cellsWithForces = MakeCellsWithForces(width, height, rng);

        const float weightMult = RandomFloat(rng, 0.9f, 1.1f);

        auto grid1 = grid;
        auto grid2 = grid;

        orig_dll::gridSize->x = width;
        orig_dll::gridSize->y = height;
        *orig_dll::grid = grid1.data();
        *orig_dll::itemsData = items.data();

        g_gridSize.x = width;
        g_gridSize.y = height;
        g_grid = grid2.data();
        g_itemsData = items.data();

        std::printf("Checking iteration %u... (elapsed: %lld ms)\n", iter, std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count());

        (void)orig_dll::DllProcessForces(grid1.data(), items.data(), cellsWithForces.data(), cellsWithForces.size(), weightMult);
        (void)DllProcessForces(grid2.data(), items.data(), cellsWithForces.data(), cellsWithForces.size(), weightMult);

        if (!CheckGrid(grid1, grid2, width, height)) {
            std::printf("Iteration %u: grid mismatch (w=%u h=%u nbCells=%zu weightMult=%f)\n", iter, width, height, cellsWithForces.size(), weightMult);
            std::printf("  items (%zu):\n", items.size());
            for (size_t i = 0; i < items.size(); ++i) {
                std::printf("    item[%zu]: block=%d door=%d recv=%d weight=%f\n", i, items[i].m_isBlock, items[i].m_isBlockDoor, items[i].m_isReceivingForces, items[i].m_weight);
            }
            std::printf("  cells (%zu):\n", cellsWithForces.size());
            return 1;
        }
    }
    std::printf("All %u DllProcessForces tests passed.\n", iterations);
}
