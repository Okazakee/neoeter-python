#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/TestroomMode.h>

#include <cmath>
#include <vector>

bool ScriptTuple_GetThingInstance(ScriptObject* poArgs, int pos, CGraphicThingInstance** ppRetThingInstance)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetHandle(poArgs, pos, &pThingInstance))
		return false;

	if (!pThingInstance)
		return false;

	*ppRetThingInstance = pThingInstance;
	return true;
}

ScriptObject* grpThingGenerate(ScriptObject* poSelf, ScriptObject* poArgs)
{
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 0, &szFileName))
		return Script_BuildException();

	if (strlen(szFileName) <= 0)
		return Script_BuildHandle(NULL);

	CResource* pResource = CResourceManager::Instance().GetResourcePointer(szFileName);

	if (!pResource->IsType(CGraphicThing::Type()))
		return Script_BuildException();

	CGraphicThingInstance* pThingInstance = CGraphicThingInstance::New();
	pThingInstance->ReserveModelThing(1);
	pThingInstance->ReserveModelInstance(1);
	pThingInstance->RegisterModelThing(0, static_cast<CGraphicThing*>(pResource));
	pThingInstance->SetModelInstance(0, 0, 0);
	return Script_BuildHandle(pThingInstance);
}

ScriptObject* grpThingDelete(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	CGraphicThingInstance::Delete(pThingInstance);
	return Script_BuildNone();
}

ScriptObject* grpThingSetFileName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	CResource* pResource = CResourceManager::Instance().GetResourcePointer(szFileName);

	if (!pResource->IsType(CGraphicThing::Type()))
		return Script_BuildException();

	pThingInstance->Clear();
	pThingInstance->ReserveModelThing(1);
	pThingInstance->ReserveModelInstance(1);
	pThingInstance->RegisterModelThing(0, static_cast<CGraphicThing*>(pResource));
	pThingInstance->SetModelInstance(0, 0, 0);
	return Script_BuildNone();
}

ScriptObject* grpThingRender(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	pThingInstance->Render();
	return Script_BuildNone();
}

ScriptObject* grpThingUpdate(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	pThingInstance->Update();
	pThingInstance->Deform();
	return Script_BuildNone();
}

ScriptObject* grpSetThingPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	float x;
	if (!ScriptTuple_GetFloat(poArgs, 1, &x))
		return Script_BuildException();

	float y;
	if (!ScriptTuple_GetFloat(poArgs, 2, &y))
		return Script_BuildException();

	float z;
	if (!ScriptTuple_GetFloat(poArgs, 3, &z))
		return Script_BuildException();

	pThingInstance->SetPosition(x, y, z);
	// E07: the script is the caller here, so it cannot commit the transform the
	// way CActorInstance::INSTANCEBASE_Transform does.  Transform() rebuilds the
	// world matrix from the rotation + position and is otherwise only called by
	// effects, so without it SetPosition/SetRotation never reached the deformed
	// model (the thing kept rendering at the model origin).
	pThingInstance->Transform();
	return Script_BuildNone();
}

ScriptObject* grpSetThingRotation(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	float fDegree;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fDegree))
		return Script_BuildException();

	pThingInstance->SetRotation(fDegree);
	// E07: commit the rotation into the world matrix (see grpSetThingPosition).
	pThingInstance->Transform();
	return Script_BuildNone();
}

ScriptObject* grpSetThingScale(ScriptObject* poSelf, ScriptObject* poArgs)
{
	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	float x;
	if (!ScriptTuple_GetFloat(poArgs, 1, &x))
		return Script_BuildException();
	float y;
	if (!ScriptTuple_GetFloat(poArgs, 2, &y))
		return Script_BuildException();
	float z;
	if (!ScriptTuple_GetFloat(poArgs, 3, &z))
		return Script_BuildException();

	pThingInstance->SetScale(x, y, z);
	return Script_BuildNone();
}

ScriptObject* grpThingRegisterMotion(ScriptObject* poSelf, ScriptObject* poArgs)
{
	if (ScriptTuple_Size(poArgs) != 3)
		return Script_BuildException("grpThing.RegisterMotion expects 3 arguments (thing, key, filename)");

	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	int iMotionKey;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iMotionKey))
		return Script_BuildException();

	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 2, &szFileName))
		return Script_BuildException();

	if (strlen(szFileName) <= 0)
		return Script_BuildException("grpThing.RegisterMotion: empty filename");

	CResource* pResource = CResourceManager::Instance().GetResourcePointer(szFileName);

	if (!pResource->IsType(CGraphicThing::Type()))
		return Script_BuildException("Resource is not a thing (filename: %s)", szFileName);

	pThingInstance->RegisterMotionThing(static_cast<uint32_t>(iMotionKey), static_cast<CGraphicThing*>(pResource));
	return Script_BuildNone();
}

ScriptObject* grpThingSetMotion(ScriptObject* poSelf, ScriptObject* poArgs)
{
	if (ScriptTuple_Size(poArgs) != 5)
		return Script_BuildException("grpThing.SetMotion expects 5 arguments (thing, key, blendTime, loopCount, speedRatio)");

	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	int iMotionKey;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iMotionKey))
		return Script_BuildException();

	float fBlendTime;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fBlendTime))
		return Script_BuildException();

	int iLoopCount;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iLoopCount))
		return Script_BuildException();

	float fSpeedRatio;
	if (!ScriptTuple_GetFloat(poArgs, 4, &fSpeedRatio))
		return Script_BuildException();

	if (!pThingInstance->SetMotion(static_cast<uint32_t>(iMotionKey), fBlendTime, iLoopCount, fSpeedRatio))
		return Script_BuildException("grpThing.SetMotion: motion key %d is not registered", iMotionKey);

	return Script_BuildNone();
}

ScriptObject* grpThingSetLocalTime(ScriptObject* poSelf, ScriptObject* poArgs)
{
	if (ScriptTuple_Size(poArgs) != 2)
		return Script_BuildException("grpThing.SetLocalTime expects 2 arguments (thing, time)");

	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	float fLocalTime;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fLocalTime))
		return Script_BuildException();

	pThingInstance->__SetLocalTime(fLocalTime);
	return Script_BuildNone();
}

ScriptObject* grpThingGetLocalTime(ScriptObject* poSelf, ScriptObject* poArgs)
{
	if (ScriptTuple_Size(poArgs) != 1)
		return Script_BuildException("grpThing.GetLocalTime expects 1 argument (thing)");

	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	return Script_BuildValue("f", pThingInstance->GetLocalTime());
}

// E07 D6: testroom-only observation of the actor transform.  Both getters read
// the ACTUAL engine world matrix (what CGraphicObjectInstance::Transform()
// committed and what the deformed model renders with), never a value cached
// from the setter call, so the scene can verify the submitted transform.
ScriptObject* grpThingGetPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	if (ScriptTuple_Size(poArgs) != 1)
		return Script_BuildException("grpThing.GetPosition expects 1 argument (thing)");

	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	const D3DXMATRIX& mat = pThingInstance->GetTransform();
	return Script_BuildValue("fff", mat._41, mat._42, mat._43);
}

ScriptObject* grpThingGetRotation(ScriptObject* poSelf, ScriptObject* poArgs)
{
	if (ScriptTuple_Size(poArgs) != 1)
		return Script_BuildException("grpThing.GetRotation expects 1 argument (thing)");

	CGraphicThingInstance* pThingInstance;
	if (!ScriptTuple_GetThingInstance(poArgs, 0, &pThingInstance))
		return Script_BuildException();

	// z rotation recovered from the world matrix rows: SetRotation writes
	// D3DXMatrixRotationZ, so model +x maps to (m._11, m._12)
	const D3DXMATRIX& mat = pThingInstance->GetTransform();
	const float fDegree = static_cast<float>(std::atan2(mat._12, mat._11) * 57.29577951308232);
	return Script_BuildValue("f", fDegree);
}

void initgrpThing()
{
	// Always registered, in normal and testroom mode alike.
	static ScriptMethodDef s_methods[] =
		{
			{"Update", grpThingUpdate, SCRIPT_VARARGS, NULL},
			{"Render", grpThingRender, SCRIPT_VARARGS, NULL},
			{"SetPosition", grpSetThingPosition, SCRIPT_VARARGS, NULL},
			{"Generate", grpThingGenerate, SCRIPT_VARARGS, NULL},
			{"Delete", grpThingDelete, SCRIPT_VARARGS, NULL},
			{"SetFileName", grpThingSetFileName, SCRIPT_VARARGS, NULL},
			{"SetRotation", grpSetThingRotation, SCRIPT_VARARGS, NULL},
			{"SetScale", grpSetThingScale, SCRIPT_VARARGS, NULL},
			{"RegisterMotion", grpThingRegisterMotion, SCRIPT_VARARGS, NULL},
			{"SetMotion", grpThingSetMotion, SCRIPT_VARARGS, NULL},
			{"SetLocalTime", grpThingSetLocalTime, SCRIPT_VARARGS, NULL},
			{"GetLocalTime", grpThingGetLocalTime, SCRIPT_VARARGS, NULL},
			{NULL, NULL, 0, NULL},
		};

	// E07 gating: the actor observation getters exist only in testroom mode
	// (the mode was frozen through TestroomMode_Initialize before any module
	// registration); standalone registration defaults to off.
	static ScriptMethodDef s_testroomMethods[] =
		{
			{"GetPosition", grpThingGetPosition, SCRIPT_VARARGS, NULL},
			{"GetRotation", grpThingGetRotation, SCRIPT_VARARGS, NULL},
			{NULL, NULL, 0, NULL},
		};

	const uint32_t baseCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	if (!TestroomMode_IsEnabled())
	{
		ScriptModule_Create("grpThing", s_methods);
		return;
	}

	// The frozen mode cannot change after startup, so the merged table is
	// built once and stays alive for the module dictionary.
	static std::vector<ScriptMethodDef> s_enabledMethods;
	if (s_enabledMethods.empty())
	{
		const uint32_t testroomCount = sizeof(s_testroomMethods) / sizeof(s_testroomMethods[0]) - 1;
		s_enabledMethods.assign(s_methods, s_methods + baseCount);
		s_enabledMethods.insert(s_enabledMethods.end(), s_testroomMethods, s_testroomMethods + testroomCount);
		ScriptMethodDef terminator = {NULL, NULL, 0, NULL};
		s_enabledMethods.push_back(terminator);
	}
	ScriptModule_Create("grpThing", &s_enabledMethods[0]);
}
