# GTAVI-Classes

RAGE 9 / GTA VI header-only class layouts, ECS components, pools, and RVA/offset definitions.

> This repository will be continuously updated as new structs, components, and offsets are reversed and verified. Everyone is welcome to contribute via Pull Requests or Issues.

## Structure

- `entity/` — `fwEntity`, `fwDynamicEntityData`, `fwGuid`, `fwEntityPoolTable`
- `modelinfo/` — `CBaseModelInfo`, `CPedModelInfo`, `CVehicleModelInfo`
- `network/` — `rlGamerHandle`, `rlGamerInfo`, `CTunables`, `CNetworkSpawnConfig`, `CNetworkTime`
- `object/` — `CObject`, `CObjectPopulation`, `CPickup`
- `ped/` — `CPed`, `CPedPopulation`, `CPedHealthData`, `CPedIntelligence`, `CPedMotion`, `CPedTask`, `CPedWeaponManager`
- `player/` — `CPlayerInfo`, `CPlayerTargeting`, `CPlayerSpecialAbility`, `CPlayerWorldMgr`, `CWanted`
- `rage/` — `grcContext`, `grcEffect`, `grcHud`, `grcImage`, `grcTexture`, `grcTextureFactory`, `fwBasePool`, `CEcsWorld`, `atString`, `atArray`, `strStreamingEngine`, `sysMemAllocator`
- `script/` — `scrThread`, `scrProgram`
- `vehicle/` — `CVehicle`, `CVehicleFactory`, `CVehicleHandling`, `CVehicleDamage`, `CVehicleAppearance`, `CVehicleCustomization`, `CVehicleSeatManager`, `CVehicleWheel`
- `vfx/` — `CCoronas`, `CPtFxManager`, `CPuddles`, `CVfxWheel`
- `weapon/` — `CExplosion`, `CWeaponInfo`
- `world/` — `CSky`, `CTimeCycle`, `CWeather`

## Contributing

Contributions are open to everyone:
- Keep headers clean and self-contained with verified offsets (static_assert where possible).
- Prefer short offset/helper comments only.
- Open a Pull Request or Issue to add or update classes.
