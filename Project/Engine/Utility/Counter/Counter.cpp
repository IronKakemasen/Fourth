#include "PreCompileHeader.h"
#include "Counter.h"

Counter::Counter(Type type_,bool doRestart_)
	:type(type_)
{
	doRestart_ ? Restart() : Finish();
}

void Counter::SetTime(float time_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		time_ > 0.0f,
		"time_を0より大きくしてくれ",
		"Counter.cpp"
	);

	inv_Time = 1.0f / time_;
}

void Counter::Finish()
{
	counter = type == Type::kAdd ? 1.0f : 0.0f;
}

void Counter::Restart()
{
	//カウント値をリセットする
	counter = float(type);
}

void Counter::Add(float deltaTime_)
{
	if (counter < 1.0f)
	{
		counter += inv_Time * deltaTime_ * counterScale;

		counter = Comparison::Min(counter, 1.0f);
	}
}

void Counter::Substract(float deltaTime_)
{
	if (counter > 0.0f)
	{
		counter -= inv_Time * deltaTime_ * counterScale;

		counter = Comparison::Max(counter, 0.0f);
	}
}

void Counter::Count(float deltaTime_)
{
	if (type == Type::kAdd) Add(deltaTime_);
	else Substract(deltaTime_);
}

void Counter::ScaleCounter(float scale_)
{
#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		scale_ >= 0.0f,
		"scale_をマイナスにしないでくれ",
		"Counter.cpp"
	);

#endif // _DEBUG

	counterScale = scale_;
}

bool Counter::IsEnd()const
{
	if (type == Type::kAdd)
	{
		if (counter >= 1.0f)
		{
			return true;
		}
	}
	else
	{
		if (counter <= 0.0f)
		{
			return true;
		}
	}

	return false;
}
