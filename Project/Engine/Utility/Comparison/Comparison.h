#pragma once

namespace Comparison
{
	template<typename ValueType>
	[[nodiscard]] ValueType Max(ValueType const lVal_, ValueType const rVal_)
	{
		return (lVal_ >= rVal_) ? lVal_ : rVal_;
	}

	template<typename ValueType>
	[[nodiscard]] ValueType Min(ValueType const lVal_, ValueType const rVal_)
	{
		return (lVal_ <= rVal_) ? lVal_ : rVal_;
	}

	template<typename ValueType>
	[[nodiscard]] int Sign(ValueType const val_)
	{
		return (val_ > 0) - (val_ < 0);
	}

	template<typename ValueType>
	[[nodiscard]] ValueType Clamp(ValueType const val_, ValueType const min_, ValueType const max_)
	{
		if (val_ < min_) return min_;
		if (val_ > max_) return max_;

		return val_;
	}

}

