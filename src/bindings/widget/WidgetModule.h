#pragma once

#include <Neoeter/Python/Bindings/StdAfx.h>

bool ScriptTuple_GetWindow(ScriptObject* poArgs, int pos, UI::CWindow** ppRetWindow);

const ScriptMethodDef* WindowManagerModuleMethods(uint32_t* puCount);
const ScriptMethodDef* WindowModuleMethods(uint32_t* puCount);
const ScriptMethodDef* SlotWindowModuleMethods(uint32_t* puCount);
const ScriptMethodDef* TextLineModuleMethods(uint32_t* puCount);
const ScriptMethodDef* NumberLineModuleMethods(uint32_t* puCount);
const ScriptMethodDef* ImageBoxModuleMethods(uint32_t* puCount);
const ScriptMethodDef* ButtonModuleMethods(uint32_t* puCount);
