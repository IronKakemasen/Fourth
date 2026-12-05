#pragma once

class DebugContext;

class Logger
{
	friend class DebugContext;

public:

	enum class Priority
	{
		kInfo,
		kWarning,
		kError,
		kCount
	};

	static void Log(std::string const& message_, const std::string& fileName_ = "");
	static void Entry(const std::string& message_);
	static void End(const std::string& message_);

	template<Priority priority>
	static void ConsoleLog(std::string const& message_, const std::string& fileName_ = "");

private:

	static void Init();
	static std::deque<std::pair<Priority, std::string>> const& WatchConsoleLogTexts();

	static inline std::ofstream logFIle;

	//コンソール画面でのログ出力用
	static inline constexpr size_t kMaxSizeOfConsoleLogTexts = 300;
	static inline std::deque<std::pair<Priority, std::string>> consoleLogTexts;
};


