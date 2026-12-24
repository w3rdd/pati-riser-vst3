// License: MIT with Commons Clause (free to use and modify, not to sell), see LICENSE
// Pati, Copyright (C) 2026 Doğucan Ali Aslantürk (W3RDD)
#pragma once
#ifndef PATI_FX
#define PATI_FX 0
#endif
#define DISTRHO_PLUGIN_BRAND "W3RDD"
#define DISTRHO_PLUGIN_BRAND_ID W3rd
#if PATI_FX
#define DISTRHO_PLUGIN_NAME "Pati FX"
#define DISTRHO_PLUGIN_URI "urn:w3rdd:pati-fx"
#define DISTRHO_PLUGIN_CLAP_ID "w3rdd.pati-fx"
#define DISTRHO_PLUGIN_UNIQUE_ID LodF
#define DISTRHO_PLUGIN_NUM_INPUTS 2
#define DISTRHO_PLUGIN_IS_SYNTH 0
#define DISTRHO_PLUGIN_VST3_CATEGORIES "Fx|Filter|Stereo"
#else
#define DISTRHO_PLUGIN_NAME "Pati"
#define DISTRHO_PLUGIN_URI "urn:w3rdd:pati"
#define DISTRHO_PLUGIN_CLAP_ID "w3rdd.pati"
#define DISTRHO_PLUGIN_UNIQUE_ID LodI
#define DISTRHO_PLUGIN_NUM_INPUTS 0
#define DISTRHO_PLUGIN_IS_SYNTH 1
#define DISTRHO_PLUGIN_VST3_CATEGORIES "Instrument|Synth|Stereo"
#endif
#define DISTRHO_PLUGIN_NUM_OUTPUTS 2
#define DISTRHO_PLUGIN_HAS_UI 1
#define DISTRHO_PLUGIN_IS_RT_SAFE 1
#define DISTRHO_PLUGIN_WANT_MIDI_INPUT 1
#define DISTRHO_PLUGIN_WANT_TIMEPOS 1
#define DISTRHO_UI_USE_NANOVG 1
#define DISTRHO_UI_USER_RESIZABLE 1
#define DISTRHO_UI_DEFAULT_WIDTH 800
#define DISTRHO_UI_DEFAULT_HEIGHT 682
