#pragma once

class DebugContext;

class Logger
{
	friend class DebugContext;

public:

	enum Priority
	{
		kInfo,
		kWarning,
		kError,
		kSystemLike,
		kCount
	};

	static void Log(std::string const& message_, const std::string& fileName_ = "");
	static void Entry(const std::string& message_);
	static void End(const std::string& message_);

	template<Priority priority>
	static void ConsoleLog(std::string const& message_, const std::string& fileName_ = "");

private:

	//Loggerの初期化関数2種
	static void InitDebugLogFile();
	static void InitConsoleLogFile();

	//ファイルを作成し、書き込み可能状態にする
	static void OpenFile
	(
		std::ofstream& file_,
		std::string const& filePath_,
		std::string const& fileName = ""
	);

	static std::deque<std::pair<Priority, std::string>> const& WatchConsoleLogTexts();
	//コンソールログのクリア
	static void ClearConsoleLog();
	//consoleLogFileの中身をコンソールログとして出力する
	static void OutputConsoleLog(std::string const& fileName_);


	//デバッグログ用の書き込み先
	static inline std::ofstream logFile;
	//コンソールログ用
	static inline std::ofstream consoleLogFile;

	//コンソール画面でのログ出力用
	static inline constexpr size_t kMaxSizeOfConsoleLogTexts = 300;
	static inline std::deque<std::pair<Priority, std::string>> consoleLogTexts;
	
	//ファイルの格納先、フォルダ名
	static inline const std::filesystem::path kConsoleLogFolderPath = "Log/ConsoleLog";
	static inline const std::filesystem::path kDebugLogFolderPath = "Log/DebugLog";
	static inline const std::string kConsoleLogPath = "Log/ConsoleLog/";
	static inline const std::string kDebugLogPath = "Log/DebugLog/";


};


