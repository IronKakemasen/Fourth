#pragma once

class Counter
{
public:

	enum class Type
	{
		kAdd,
		kSubstract
	};

	Counter(Type type_, bool doRestart_);

	void Count(float deltaTime_);
	//カウントのスケール値を変える
	void ScaleCounter(float scale_);
	//終わりを告げる
	bool IsEnd()const;
	void Restart();
	void Finish();
	void SetTime(float time_);


private:

	void Add(float deltaTime_);
	void Substract(float deltaTime_);

	float inv_Time = 1.0f;
	float counter = 0.0f;
	//通常のカウントをスケーリングしたいとき
	float counterScale = 1.0f;
	Type type = Type::kAdd;
};

