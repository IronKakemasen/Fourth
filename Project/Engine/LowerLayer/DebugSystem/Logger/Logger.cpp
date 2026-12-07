#include "Logger.h"

void Logger::InitDebugLogFile()
{
	static int onlyOnce{ };
	if (onlyOnce++ > 0) return;

	//ログファイル格納先フォルダの作成
	std::filesystem::create_directories(kDebugLogFolderPath);

	//デバッグログは初動で開いておく
	OpenFile(logFile, kDebugLogPath);
}

void Logger::InitConsoleLogFile()
{
	static int onlyOnce{ };
	if (onlyOnce++ > 0) return;

	std::filesystem::create_directories(kConsoleLogFolderPath);
}


void Logger::OpenFile
(
	std::ofstream& file_,
	std::string const& filePath_,
	std::string const& fileName
)
{
	std::string logFilePath = filePath_;

	//保存時ファイル名の指定が無ければ現在時刻を入れておく
	if (fileName.size() == 0)
	{
		//現在時刻を取得
		auto now = std::chrono::system_clock::now();
		std::time_t time_t_now = std::chrono::system_clock::to_time_t(now);

		std::tm localTime{};
		localtime_s(&localTime, &time_t_now);

		//バッファに "YYYYMMDD_HHMMSS" を書き込む
		char buffer[32];
		std::strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", &localTime);

		std::string dateString(buffer);
		logFilePath += dateString;
	}

	logFilePath += fileName + ".log";

	file_.open(logFilePath);
}


void Logger::OutputConsoleLog(std::string const& fileName_)
{
#ifndef NDEBUG

	//一度だけ呼ばれるコンソールログ用初期化
	InitConsoleLogFile();

	//コンソール用のログファイルを開く
	OpenFile(consoleLogFile, kConsoleLogPath, fileName_);

	//consoleLogTextsの中身を全て書き込む
	for (auto const& text : consoleLogTexts)
	{
		consoleLogFile << text.second << std::endl;
	}

	consoleLogFile.clear();
	consoleLogFile.close();

#endif // !NDEBUG
}


///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Logger::Log(std::string const& message_, const std::string& fileName_)
{
#ifdef _DEBUG

	InitDebugLogFile();

	std::string output = message_;

	if (fileName_.size() > 0)
	{
		static std::string space = " ";
		static std::string colon = ": ";
		static int const numSpace = 88;
		int numSpaceRequired = numSpace - (int)message_.size();

		for (int i = 0;i < numSpaceRequired;++i)
		{
			output += space;
		}

		output += colon + fileName_;
	}

	logFile << output << std::endl;
	OutputDebugStringA((output + "\n").c_str());

#endif
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Logger::Entry(const std::string& message_)
{
#ifdef _DEBUG

	InitDebugLogFile();

	std::string output = "\n[ Entry ]=======----[ " + message_ + " ]----";

	static std::string const lineBreak = "\n";
	static std::string const doubleLine = "=";

	static int const numEnd = 90;
	int numCharRequired = numEnd - (int)output.size();
	for (int i = 0;i < numCharRequired;++i)
	{
		output += doubleLine;
	}

	output += lineBreak;

	logFile << output << std::endl;
	OutputDebugStringA(output.c_str());
#endif

}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Logger::End(const std::string& message_)
{
#ifdef _DEBUG

	InitDebugLogFile();

	std::string output = "\n[ End ]=========----[ " + message_ + " ]----";

	static std::string const lineBreak = "\n";
	static std::string const doubleLine = "=";

	static int const numEnd = 90;
	int numCharRequired = numEnd - (int)output.size();
	
	for (int i = 0;i < numCharRequired;++i)
	{
		output += doubleLine;
	}

	output += lineBreak;

	logFile << output << std::endl;
	OutputDebugStringA(output.c_str());

#endif
}

template<Logger::Priority priority>
void Logger::ConsoleLog(std::string const& message_, const std::string& fileName_)
{
#ifndef NDEBUG

	static_assert(priority != Priority::kCount, "do not select kCount at ConsoleLog()");

	std::pair<Priority, std::string> priority_Message;
	priority_Message.first = priority;

	priority_Message.second = message_;
	if (fileName_.size() > 0) priority_Message.second = message_ + "    ( " + fileName_ + " )";

	consoleLogTexts.push_back(std::move(priority_Message));

	if (consoleLogTexts.size() > kMaxSizeOfConsoleLogTexts)
	{
		consoleLogTexts.pop_front();
	}

#endif // !NDEBUG

}

std::deque<std::pair<Logger::Priority, std::string>> const& Logger::WatchConsoleLogTexts()
{
	return consoleLogTexts;
}

void Logger::ClearConsoleLog()
{
	consoleLogTexts.clear();
}




template
void Logger::ConsoleLog<Logger::Priority::kInfo>(std::string const& message_, const std::string& fileName_);
template
void Logger::ConsoleLog<Logger::Priority::kWarning>(std::string const& message_, const std::string& fileName_);
template
void Logger::ConsoleLog<Logger::Priority::kError>(std::string const& message_, const std::string& fileName_);
template
void Logger::ConsoleLog<Logger::Priority::kSystemLike>(std::string const& message_, const std::string& fileName_);
