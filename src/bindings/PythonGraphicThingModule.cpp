#include <Neoeter/Python/Bindings/StdAfx.h>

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

void initgrpThing()
{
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

	ScriptModule_Create("grpThing", s_methods);
}
