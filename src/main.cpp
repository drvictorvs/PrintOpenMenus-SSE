// PrintOpenMenus: a console command that lists every open menu by name, with the SWF file
// its Scaleform movie was loaded from.
//
// Skyrim has no API for adding console commands, so, like SKSE's own GetSKSEVersion, this
// takes over a vanilla command that does nothing on PC and gives it a new name, help text and
// function. The donor is picked after every plugin has loaded (kPostLoad), so a command
// another plugin already renamed is never taken.

namespace
{
	constexpr auto kLongName = "PrintOpenMenus";
	constexpr auto kShortName = "pom";
	constexpr auto kHelpText = "Prints every open menu: its name and the SWF file it loaded";

	// Vanilla commands with no use on PC, tried in order. SKSE already uses ForceRSXCrash.
	constexpr std::array kDonorCommands{ "ToggleESRAM", "BetaComment" };

	// The name the menu was registered under (UI::menuMap), e.g. "Console" or "HUD Menu".
	std::string_view MenuName(RE::UI* a_ui, const RE::IMenu* a_menu)
	{
		for (const auto& entry : a_ui->menuMap) {
			if (entry.second.menu.get() == a_menu) {
				return entry.first.c_str();
			}
		}
		return {};
	}

	// The file the menu's movie came from, e.g. "Interface/console.swf".
	std::string_view SwfFile(const RE::IMenu* a_menu)
	{
		const auto movie = a_menu->uiMovie.get();
		if (!movie) {
			return {};
		}
		const auto definition = movie->GetMovieDef();
		if (!definition) {
			return {};
		}
		const auto url = definition->GetFileURL();
		return url ? url : std::string_view{};
	}

	void Print(RE::ConsoleLog* a_console, const std::string& a_line)
	{
		a_console->Print("%s", a_line.c_str());  // "%s", so a % in a name prints as itself
		REX::INFO("{}", a_line);                 // and a copy in PrintOpenMenus.log
	}

	void PrintOpenMenus()
	{
		const auto console = RE::ConsoleLog::GetSingleton();
		const auto ui = RE::UI::GetSingleton();
		if (!console || !ui) {
			return;
		}

		// The menu stack is the list of open menus. Console commands run on the thread that
		// processes UI messages, so it can't change under us; holding references to the menus
		// keeps them alive while we print anyway.
		const std::vector<RE::GPtr<RE::IMenu>> menus(ui->menuStack.begin(), ui->menuStack.end());

		Print(console, std::format("{} open menu{}:", menus.size(), menus.size() == 1 ? "" : "s"));
		for (std::size_t i = 0; i < menus.size(); ++i) {
			const auto menu = menus[i].get();
			if (!menu) {
				continue;
			}
			const auto name = MenuName(ui, menu);
			const auto swf = SwfFile(menu);
			Print(console, std::format("  {:>2}. {} -> {}",
								 i + 1,
								 name.empty() ? "<unregistered menu>" : name,
								 swf.empty() ? "<no movie>" : swf));
		}
	}

	bool Execute(const RE::SCRIPT_PARAMETER*, RE::SCRIPT_FUNCTION::ScriptData*, RE::TESObjectREFR*,
		RE::TESObjectREFR*, RE::Script*, RE::ScriptLocals*, double&, std::uint32_t&)
	{
		PrintOpenMenus();
		return true;
	}

	// True when some console command already answers to this short name.
	bool ShortNameTaken(std::string_view a_shortName)
	{
		const auto commands = RE::SCRIPT_FUNCTION::GetFirstConsoleCommand();
		for (std::uint32_t i = 0; i < RE::SCRIPT_FUNCTION::Commands::kConsoleCommandsEnd; ++i) {
			const auto shortName = commands[i].shortName;
			if (shortName && _stricmp(shortName, a_shortName.data()) == 0) {
				return true;
			}
		}
		return false;
	}

	void RegisterCommand()
	{
		if (RE::SCRIPT_FUNCTION::LocateConsoleCommand(kLongName)) {
			REX::WARN("{} is already a console command (is the plugin installed twice?)", kLongName);
			return;
		}

		for (const auto donorName : kDonorCommands) {
			const auto donor = RE::SCRIPT_FUNCTION::LocateConsoleCommand(donorName);
			if (!donor) {
				continue;
			}

			auto command = *donor;
			command.functionName = kLongName;
			command.shortName = ShortNameTaken(kShortName) ? "" : kShortName;
			command.helpString = kHelpText;
			command.referenceFunction = false;
			command.SetParameters();  // no parameters
			command.executeFunction = &Execute;
			command.conditionFunction = nullptr;
			command.editorFilter = false;
			command.invalidatesCellList = false;

			if (!REL::WriteSafeData(donor, command)) {
				REX::ERROR("could not write the console command table");
				return;
			}
			REX::INFO("registered console command {} ({}) in place of {}",
				kLongName, *command.shortName ? command.shortName : "no short name", donorName);
			return;
		}

		REX::ERROR("no unused console command left to take over; {} is not available", kLongName);
	}

	void OnMessage(SKSE::MessagingInterface::Message* a_message)
	{
		if (a_message->type == SKSE::MessagingInterface::kPostLoad) {
			RegisterCommand();
		}
	}
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);

	if (!SKSE::GetMessagingInterface()->RegisterListener(OnMessage)) {
		REX::ERROR("could not register for SKSE messages");
		return false;
	}
	return true;
}
