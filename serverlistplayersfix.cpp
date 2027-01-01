// 2027-01-01 CS2GO Names, based on Source2ZE v2.2
// Modified by CS2GO: connected roster for A2S_PLAYER, GPL-3.0
/**
 * =============================================================================
 * ServerListPlayersFix
 * Copyright (C) 2024 Poggu
 * =============================================================================
 *
 * This program is free software; you can redistribute it and/or modify it under
 * the terms of the GNU General Public License, version 3.0, as published by the
 * Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <stdio.h>
#include "serverlistplayersfix.h"
#include "engine2/ivengineserver2.h"
#include <steam/steam_gameserver.h>
#include "utils/module.h"
#include "schemasystem/schemasystem.h"
#include "cs2_sdk/entity/cbaseplayercontroller.h"
#include "version_gen.h"

class GameSessionConfiguration_t { };

KHook::Virtual<IServerGameDLL, void, bool, bool, bool> gameFrameHook(&IServerGameDLL::GameFrame, &g_ServerListPlayersFix, nullptr, &ServerListPlayersFix::Hook_GameFrame);

#ifdef _WIN32
#define ROOTBIN "/bin/win64/"
#define GAMEBIN "/csgo/bin/win64/"
#else
#define ROOTBIN "/bin/linuxsteamrt64/"
#define GAMEBIN "/csgo/bin/linuxsteamrt64/"
#endif


ServerListPlayersFix g_ServerListPlayersFix;
ICvar *icvar = NULL;
IServerGameDLL* server = NULL;
IVEngineServer* engine = NULL;
IServerGameClients* gameclients = NULL;
CGameEntitySystem* g_pEntitySystem = nullptr;

#include "names.h"
#include <mutex>
#include <atomic>
#include <chrono>
#include <map>
#include <cstdio>
// KHook post callback
namespace {
using Clock9018=std::chrono::steady_clock;
std::mutex guard9018;
std::vector<names::Row> roster9018;
Clock9018::time_point updated9018;
std::map<int,std::pair<unsigned long long,Clock9018::time_point>> starts9018;
std::atomic<unsigned> seen9018{0}, changed9018{0};
ISteamGameServer *api9018=nullptr;
KHook::Return<int> outgoing9018(ISteamGameServer*,void *buf,int cap,uint32*,uint16*){
 int n=KHook::GetCurrentReturn<int>();
 if(n>=6 && n<=cap && buf && !std::memcmp(buf,"\xff\xff\xff\xff" "D",5)){
  ++seen9018;
  int len=0;
  {
   std::lock_guard<std::mutex> l(guard9018);
   if(Clock9018::now()-updated9018<std::chrono::seconds(3))
    len=names::rewrite(buf,n,cap,roster9018);
  }
  if(len){ ++changed9018; return {KHook::Action::Override,len}; }
 }
 return {KHook::Action::Ignore,0};
}
KHook::Virtual<ISteamGameServer,int,void*,int,uint32*,uint16*> queryHook9018(
 &ISteamGameServer::GetNextOutgoingPacket,nullptr,&outgoing9018);
void clear9018(){
 std::lock_guard<std::mutex> l(guard9018);
 roster9018.clear(); starts9018.clear();
}
void detach9018(){
 if(api9018){
  queryHook9018.Remove(api9018);
  api9018=nullptr;
 }
 clear9018();
}
}

PLUGIN_EXPOSE(ServerListPlayersFix, g_ServerListPlayersFix);
bool ServerListPlayersFix::Load(PluginId id, ISmmAPI *ismm, char *error, size_t maxlen, bool late)
{
	PLUGIN_SAVEVARS();

	GET_V_IFACE_CURRENT(GetEngineFactory, icvar, ICvar, CVAR_INTERFACE_VERSION);
	GET_V_IFACE_ANY(GetServerFactory, g_pSource2Server, ISource2Server, SOURCE2SERVER_INTERFACE_VERSION);
	GET_V_IFACE_ANY(GetServerFactory, server, IServerGameDLL, INTERFACEVERSION_SERVERGAMEDLL);
	GET_V_IFACE_CURRENT(GetEngineFactory, engine, IVEngineServer, INTERFACEVERSION_VENGINESERVER);
	GET_V_IFACE_ANY(GetServerFactory, gameclients, IServerGameClients, INTERFACEVERSION_SERVERGAMECLIENTS);
	GET_V_IFACE_CURRENT(GetEngineFactory, g_pSchemaSystem, ISchemaSystem, SCHEMASYSTEM_INTERFACE_VERSION);
	GET_V_IFACE_ANY(GetEngineFactory, g_pNetworkServerService, INetworkServerService, NETWORKSERVERSERVICE_INTERFACE_VERSION);
	GET_V_IFACE_CURRENT(GetEngineFactory, g_pGameResourceServiceServer, IGameResourceService, GAMERESOURCESERVICESERVER_INTERFACE_VERSION);

	g_SMAPI->AddListener( this, this );

	gameFrameHook.Add(server);

	g_pCVar = icvar;
	ConVar_Register( FCVAR_RELEASE | FCVAR_CLIENT_CAN_EXECUTE | FCVAR_GAMEDLL );

	return true;
}

bool ServerListPlayersFix::Unload(char *error, size_t maxlen)
{
	gameFrameHook.Remove(server);
 detach9018();

	return true;
}

void ServerListPlayersFix::UpdatePlayers()
{
 auto api=SteamGameServer();
 if(!api) return;
 if(!api9018){
  queryHook9018.Add(api);
  api9018=api;
  std::printf("[CS2GO Names] attached\n");
 }
 if(api!=api9018) return;
 auto globals=engine->GetServerGlobals();
 g_pEntitySystem=GameEntitySystem();
 if(!globals || !g_pEntitySystem) return;
 auto now=Clock9018::now();
 std::vector<names::Row> rows;
 decltype(starts9018) fresh;
 for(int i=0;i<globals->maxClients;++i){
  auto c=(CBasePlayerController*)g_pEntitySystem->GetEntityInstance(CEntityIndex(i+1));
  if(!c || !c->IsConnected()) continue;
  const char* name=c->GetPlayerName();
  if(!name || !*name) continue;
  auto uid=engine->GetClientXUID(CPlayerSlot(i));
  auto prev=starts9018.find(i);
  auto start=(prev!=starts9018.end() && prev->second.first==uid)?prev->second.second:now;
  fresh[i]={uid,start};
  rows.push_back({name,static_cast<int32_t>(gameclients->GetPlayerScore(CPlayerSlot(i))),std::chrono::duration<float>(now-start).count()});
 }
 starts9018.swap(fresh);
 static unsigned last=0;
 unsigned current=seen9018.load();
 if(current!=last){
  last=current;
  std::printf("[CS2GO Names] seen=%u changed=%u slots=%u\n",current,changed9018.load(),(unsigned)rows.size());
 }
 std::lock_guard<std::mutex> l(guard9018);
 roster9018.swap(rows); updated9018=now;
}

KHook::Return<void> ServerListPlayersFix::Hook_GameFrame(IServerGameDLL* pThis, bool simulating, bool bFirstTick, bool bLastTick)
{
	static double g_flNextUpdate = 0.0;

	double curtime = Plat_FloatTime();
	if (curtime > g_flNextUpdate)
	{
		UpdatePlayers();
		
		g_flNextUpdate = curtime + 0.5;
	}

	return {KHook::Action::Ignore};
}

void ServerListPlayersFix::AllPluginsLoaded()
{
}

void ServerListPlayersFix::OnLevelInit(char const* pMapName,
	char const* pMapEntities,
	char const* pOldLevel,
	char const* pLandmarkName,
	bool loadGame,
	bool background)
{
}

void ServerListPlayersFix::OnLevelShutdown()
{
 clear9018();
}

bool ServerListPlayersFix::Pause(char *error, size_t maxlen)
{
	return true;
}

bool ServerListPlayersFix::Unpause(char *error, size_t maxlen)
{
	return true;
}

const char *ServerListPlayersFix::GetLicense()
{
	return PLUGIN_LICENSE;
}

const char *ServerListPlayersFix::GetVersion()
{
	return PLUGIN_FULL_VERSION;
}

const char *ServerListPlayersFix::GetDate()
{
	return __DATE__;
}

const char *ServerListPlayersFix::GetLogTag()
{
	return PLUGIN_LOGTAG;
}

const char *ServerListPlayersFix::GetAuthor()
{
	return PLUGIN_AUTHOR;
}

const char *ServerListPlayersFix::GetDescription()
{
	return PLUGIN_DESCRIPTION;
}

const char *ServerListPlayersFix::GetName()
{
	return PLUGIN_DISPLAY_NAME;
}

const char *ServerListPlayersFix::GetURL()
{
	return PLUGIN_URL;
}
