// SPDX-License-Identifier: GPL-3.0+
// (AI-assisted) Atomic 64-bit CPU-to-GS menu snapshot, independent of renderer headers.
// PS4SX2 ULTIMATE FR edition: 11 rows, aniso, EE speed, Turbo, 5 savestate slots, feedback banner.
#pragma once

#include <algorithm>
#include <cstdint>

namespace PS4GameMenu
{
	enum class MenuFeedback : unsigned
	{
		None = 0,
		SettingsSaved = 1,
		StateSaved = 2,
		StateLoaded = 3,
		StateEmpty = 4,
		StateError = 5,
	};

	struct InGameMenuState
	{
		bool visible = false;
		unsigned selected = 0;       // 0..11
		unsigned upscale = 1;        // 1..4
		unsigned max_upscale = 1;    // 1..4
		unsigned aspect = 0;         // 0..4
		bool show_overlay = true;
		unsigned aniso = 2;          // 0=Off, 1=4x, 2=8x, 3=16x
		unsigned ee_profile = 0;     // 0=Rapide, 1=Boost Anti-Lag, 2=Ultra Anti-Lag, 3=Compatibilité Max (100%)
		bool turbo = false;
		unsigned save_slot = 0;      // 0..4 -> Slot 1..5
		unsigned slot_mask = 0;      // bit i set if slot i+1 exists
		unsigned feedback = 0;       // MenuFeedback (0..5)
		unsigned image_preset = 0;   // 0=Standard, 1=CAS, 2=Cinéma Vif, 3=FXAA, 4=Remaster Ultime
	};

	constexpr std::uint64_t PackInGameMenuState(InGameMenuState value)
	{
		if (!value.visible)
			return 0;
		const unsigned limit = std::clamp(value.max_upscale, 1u, 4u);
		return static_cast<std::uint64_t>(std::min(value.selected, 11u) + 1u) |
			(static_cast<std::uint64_t>(std::clamp(value.upscale, 1u, limit)) << 8) |
			(static_cast<std::uint64_t>(limit) << 12) |
			(static_cast<std::uint64_t>(std::min(value.aspect, 4u)) << 16) |
			(value.show_overlay ? (std::uint64_t{1} << 20) : 0u) |
			(static_cast<std::uint64_t>(std::min(value.aniso, 3u)) << 21) |
			(static_cast<std::uint64_t>(std::min(value.ee_profile, 3u)) << 23) |
			(value.turbo ? (std::uint64_t{1} << 25) : 0u) |
			(static_cast<std::uint64_t>(std::min(value.save_slot, 4u)) << 26) |
			(static_cast<std::uint64_t>(value.slot_mask & 0x1fu) << 29) |
			(static_cast<std::uint64_t>(std::min(value.feedback, 7u)) << 34) |
			(static_cast<std::uint64_t>(std::min(value.image_preset, 4u)) << 38);
	}

	constexpr InGameMenuState UnpackInGameMenuState(std::uint64_t value)
	{
		const unsigned selection = static_cast<unsigned>(value & 0xffu);
		const unsigned limit = std::clamp(static_cast<unsigned>((value >> 12) & 0x0fu), 1u, 4u);
		InGameMenuState out{};
		out.visible = (selection != 0);
		out.selected = selection ? std::min(selection - 1u, 11u) : 0u;
		out.upscale = std::clamp(static_cast<unsigned>((value >> 8) & 0x0fu), 1u, limit);
		out.max_upscale = limit;
		out.aspect = std::min(static_cast<unsigned>((value >> 16) & 0x0fu), 4u);
		out.show_overlay = (value & (std::uint64_t{1} << 20)) != 0;
		out.aniso = std::min(static_cast<unsigned>((value >> 21) & 0x03u), 3u);
		out.ee_profile = std::min(static_cast<unsigned>((value >> 23) & 0x03u), 3u);
		out.turbo = (value & (std::uint64_t{1} << 25)) != 0;
		out.save_slot = std::min(static_cast<unsigned>((value >> 26) & 0x07u), 4u);
		out.slot_mask = static_cast<unsigned>((value >> 29) & 0x1fu);
		out.feedback = std::min(static_cast<unsigned>((value >> 34) & 0x07u), 7u);
		out.image_preset = std::min(static_cast<unsigned>((value >> 38) & 0x07u), 4u);
		return out;
	}
} // namespace PS4GameMenu
