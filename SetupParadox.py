import unreal

def create_paradox_assets():
    # 1. Definirea cailor
    base_path = "/Game/Paradox"
    maps_path = base_path + "/Maps"
    blueprints_path = base_path + "/Blueprints"
    ui_path = base_path + "/UI"
    
    # 2. Crearea folderelor daca nu exista
    unreal.EditorAssetLibrary.make_directory(maps_path)
    unreal.EditorAssetLibrary.make_directory(blueprints_path)
    unreal.EditorAssetLibrary.make_directory(ui_path)

    # 3. Crearea Nivelurilor
    levels = ["L_MainMenu", "L_Barlogul", "L_UltimaStatie"]
    for level_name in levels:
        level_path = f"{maps_path}/{level_name}"
        if not unreal.EditorAssetLibrary.does_asset_exist(level_path):
            # Cream un nivel gol si il salvam
            unreal.EditorLevelLibrary.new_level(level_path)
            unreal.EditorLevelLibrary.save_current_level()
            unreal.log(f"Nivel creat: {level_path}")

    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

    # 4. Crearea GameMode-ului
    gm_name = "BP_ParadoxGameMode"
    gm_path = f"{blueprints_path}/{gm_name}"
    if not unreal.EditorAssetLibrary.does_asset_exist(gm_path):
        gm_factory = unreal.BlueprintFactory()
        gm_factory.set_editor_property("ParentClass", unreal.GameModeBase)
        asset_tools.create_asset(gm_name, blueprints_path, None, gm_factory)
        unreal.log(f"GameMode creat: {gm_path}")

    # 5. Crearea Character-ului jucatorului
    char_name = "BP_PlayerCharacter"
    char_path = f"{blueprints_path}/{char_name}"
    if not unreal.EditorAssetLibrary.does_asset_exist(char_path):
        char_factory = unreal.BlueprintFactory()
        char_factory.set_editor_property("ParentClass", unreal.Character)
        asset_tools.create_asset(char_name, blueprints_path, None, char_factory)
        unreal.log(f"Character creat: {char_path}")

    # 6. Crearea Widget-urilor pentru UI (Meniu si HUD)
    try:
        ui_factory = unreal.WidgetBlueprintFactory()
        
        menu_name = "WBP_MainMenu"
        if not unreal.EditorAssetLibrary.does_asset_exist(f"{ui_path}/{menu_name}"):
            asset_tools.create_asset(menu_name, ui_path, None, ui_factory)
            unreal.log(f"Meniu creat: {ui_path}/{menu_name}")

        hud_name = "WBP_HUD"
        if not unreal.EditorAssetLibrary.does_asset_exist(f"{ui_path}/{hud_name}"):
            asset_tools.create_asset(hud_name, ui_path, None, ui_factory)
            unreal.log(f"HUD creat: {ui_path}/{hud_name}")
    except Exception as e:
        unreal.log_error(f"Nu s-au putut crea widget-urile: {e}")

    unreal.log("Generarea resurselor a fost finalizata cu succes!")

if __name__ == "__main__":
    create_paradox_assets()
