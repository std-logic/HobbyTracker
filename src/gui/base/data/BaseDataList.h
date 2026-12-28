#pragma once

#include "BaseData.h"

#include <common/Helper.h>

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <set>

namespace Base
{

template <std::derived_from<Data> T>
class DataList
{
public:
	DataList() = default;
	virtual ~DataList() = default;

	using ListContainer = std::vector<T>;
	using SubListContainer = std::vector<const T*>;
	using SublistsByStrings = std::unordered_map<QString, SubListContainer>;
	using Sublists2ByStrings = std::unordered_map<QString, SublistsByStrings>;
	using Sublists3ByStrings = std::unordered_map<QString, Sublists2ByStrings>;
	using SublistsByIntegers = std::unordered_map<uint32_t, SubListContainer>;
	using NumbersByStrings = std::map<QString, int>;
	using NumbersByStringsVec = std::vector<std::pair<QString, int>>;
	using NumbersByIntegers = std::map<uint32_t, int>;
	using ListOfStrings = std::set<QString>;
	using DataMethodReturningString = QString (T::*)() const;
	using DataMethodReturningStringList = QStringList (T::*)() const;
	using DataMethodReturningInteger = uint32_t (T::*)() const;
	using DataMethodReturningIntegerRange = std::pair<uint32_t, uint32_t> (T::*)() const;
	using DataMethodReturningBool = bool (T::*)() const;
	using Synonyms = std::unordered_map<QString, QString>;
	using Favorites = std::unordered_set<QString>;

	ListContainer::iterator begin() noexcept
	{ return _data_list.begin(); }
	ListContainer::const_iterator begin() const noexcept
	{ return _data_list.begin(); }

	ListContainer::iterator end() noexcept
	{ return _data_list.end(); }
	ListContainer::const_iterator end() const noexcept
	{ return _data_list.end(); }

	inline T& operator[](size_t index) noexcept
	{ return _data_list[index]; }
	inline const T& operator[](size_t index) const noexcept
	{ return _data_list[index]; }

	inline auto size() const noexcept
	{ return _data_list.size(); }

	inline bool empty() const noexcept
	{ return _data_list.empty(); }

	inline void add(const T& data)
	{ _data_list.push_back(data); }

	bool set(size_t index, const T& data)
	{
		if (index < _data_list.size()) {
			if (_data_list[index] == data) { return false; }
			_data_list[index] = data;
		} else {
			_data_list.push_back(data);
		}
		return true;
	}

	inline void del(size_t index)
	{ _data_list.erase(_data_list.begin() + index); }

	virtual void sort() {};

	int findIndexById(const QString& id)
	{
		for (size_t i = 0; i < _data_list.size(); ++i) {
			if (id == _data_list[i].id()) { return i; }
		}
		return -1;
	}

	// Return items, grouped by string values from method
	SublistsByStrings sublistsByStrings(DataMethodReturningString method) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			list[(data.*method)()].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by string values from method with synonyms
	SublistsByStrings sublistsByStrings(DataMethodReturningString method,
			const Synonyms& synonyms) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			auto str = (data.*method)();
			auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
			list[synonym_for_str].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by string values from method with condition
	SublistsByStrings sublistsByStrings(DataMethodReturningString method,
			DataMethodReturningBool condition, bool condition_on) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			list[(data.*method)()].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by string values from method with synonyms and condition
	SublistsByStrings sublistsByStrings(DataMethodReturningString method,
			const Synonyms& synonyms,
			DataMethodReturningBool condition, bool condition_on) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			auto str = (data.*method)();
			auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
			list[synonym_for_str].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by string values from method
	SublistsByStrings sublistsByStrings(DataMethodReturningStringList method) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			const auto str_list = (data.*method)();
			for (const auto& str : str_list) {
				list[str].push_back(&data);
			}
		}
		return list;
	}

	// Return items, grouped by string values from method with synonyms
	SublistsByStrings sublistsByStrings(DataMethodReturningStringList method,
			const Synonyms& synonyms) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			const auto str_list = (data.*method)();
			std::set<QString> unique_strs;
			for (const auto& str : str_list) {
				auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
				if (!unique_strs.contains(synonym_for_str)) {
					unique_strs.insert(synonym_for_str);
					list[synonym_for_str].push_back(&data);
				}
			}
		}
		return list;
	}

	// Return items, grouped by string values from method with condition
	SublistsByStrings sublistsByStrings(DataMethodReturningStringList method,
			DataMethodReturningBool condition, bool condition_on) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			const auto str_list = (data.*method)();
			for (const auto& str : str_list) {
				list[str].push_back(&data);
			}
		}
		return list;
	}

	// Return items, grouped by string values from method with synonyms and condition
	SublistsByStrings sublistsByStrings(DataMethodReturningStringList method,
			const Synonyms& synonyms,
			DataMethodReturningBool condition, bool condition_on) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			const auto str_list = (data.*method)();
			std::set<QString> unique_strs;
			for (const auto& str : str_list) {
				auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
				if (!unique_strs.contains(synonym_for_str)) {
					unique_strs.insert(synonym_for_str);
					list[synonym_for_str].push_back(&data);
				}
			}
		}
		return list;
	}

	// Return items, grouped by epoch strings (years, decades, centuries) from method
	SublistsByStrings sublistsByEpochStrings(DataMethodReturningInteger method,
			uint32_t step) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			list[Helper::epochString((data.*method)(), step)].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by epoch strings (years, decades, centuries) from method with condition
	SublistsByStrings sublistsByEpochStrings(DataMethodReturningInteger method,
			uint32_t step,
			DataMethodReturningBool condition, bool condition_on) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			list[Helper::epochString((data.*method)(), step)].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by epoch strings (years, decades, centuries) from method returning range
	SublistsByStrings sublistsByEpochStrings(DataMethodReturningIntegerRange method,
			uint32_t step) const
	{
		SublistsByStrings list;
		for (const auto& data : _data_list) {
			auto [val_min, val_max] = (data.*method)();
			if ((val_min == Global::undefined_value) || (val_max == Global::undefined_value)) {
				list[Helper::epochString(Global::undefined_value, step)].push_back(&data);
			} else {
				val_min = (val_min / step) * step;
				val_max = (val_max / step) * step;
				for (uint32_t val = val_min; val <= val_max; val += step) {
					list[Helper::epochString(val, step)].push_back(&data);
				}
			}
		}
		return list;
	}

	// Return items, grouped by integer values from method
	SublistsByIntegers sublistsByIntegers(DataMethodReturningInteger method) const
	{
		SublistsByIntegers list;
		for (const auto& data : _data_list) {
			list[(data.*method)()].push_back(&data);
		}
		return list;
	}

	// Return items, grouped by integer values from method with condition
	SublistsByIntegers sublistsByIntegers(DataMethodReturningInteger method,
			DataMethodReturningBool condition, bool condition_on) const
	{
		SublistsByIntegers list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			list[(data.*method)()].push_back(&data);
		}
		return list;
	}

	// Return list of string values from method
	ListOfStrings listOfStrings(DataMethodReturningString method) const
	{
		ListOfStrings list;
		for (const auto& data : _data_list) {
			list.insert((data.*method)());
		}
		return list;
	}

	// Return list of string values from method
	ListOfStrings listOfStrings(DataMethodReturningStringList method) const
	{
		ListOfStrings list;
		for (const auto& data : _data_list) {
			const auto str_list = (data.*method)();
			for (const auto& str : str_list) {
				list.insert(str);
			}
		}
		return list;
	}

	// Return numbers of items with the same string values of method
	NumbersByStrings numbersByStrings(DataMethodReturningString method) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			++list[(data.*method)()];
		}
		return list;
	}

	// Return numbers of items with the same string values of method with synonyms
	NumbersByStrings numbersByStrings(DataMethodReturningString method,
			const Synonyms& synonyms) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			auto str = (data.*method)();
			auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
			++list[synonym_for_str];
		}
		return list;
	}

	// Return numbers of items with the same string values of method with condition
	NumbersByStrings numbersByStrings(DataMethodReturningString method,
			DataMethodReturningBool condition, bool condition_on) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			++list[(data.*method)()];
		}
		return list;
	}

	// Return numbers of items with the same string values of method with synonyms and condition
	NumbersByStrings numbersByStrings(DataMethodReturningString method,
			const Synonyms& synonyms,
			DataMethodReturningBool condition, bool condition_on) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			auto str = (data.*method)();
			auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
			++list[synonym_for_str];
		}
		return list;
	}

	// Return numbers of items with the same string values of method
	NumbersByStrings numbersByStrings(DataMethodReturningStringList method) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			const auto str_list = (data.*method)();
			for (const auto& str : str_list) {
				++list[str];
			}
		}
		return list;
	}

	// Return numbers of items with the same string values of method with synonyms
	NumbersByStrings numbersByStrings(DataMethodReturningStringList method,
			const Synonyms& synonyms) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			const auto str_list = (data.*method)();
			std::set<QString> unique_strs;
			for (const auto& str : str_list) {
				auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
				if (!unique_strs.contains(synonym_for_str)) {
					unique_strs.insert(synonym_for_str);
					++list[synonym_for_str];
				}
			}
		}
		return list;
	}

	// Return numbers of items with the same string values of method with condition
	NumbersByStrings numbersByStrings(DataMethodReturningStringList method,
			DataMethodReturningBool condition, bool condition_on) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			const auto str_list = (data.*method)();
			for (const auto& str : str_list) {
				++list[str];
			}
		}
		return list;
	}

	// Return numbers of items with the same string values of method with synonyms and condition
	NumbersByStrings numbersByStrings(DataMethodReturningStringList method,
			const Synonyms& synonyms,
			DataMethodReturningBool condition, bool condition_on) const
	{
		NumbersByStrings list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			const auto str_list = (data.*method)();
			std::set<QString> unique_strs;
			for (const auto& str : str_list) {
				auto synonym_for_str = synonyms.contains(str) ? synonyms.at(str) : str;
				if (!unique_strs.contains(synonym_for_str)) {
					unique_strs.insert(synonym_for_str);
					++list[synonym_for_str];
				}
			}
		}
		return list;
	}

	// Convert map NumbersByStrings to sorted vector of pairs string-number with no more than max_num items
	static NumbersByStringsVec sortedVec(const NumbersByStrings& list, size_t max_num)
	{
		NumbersByStringsVec vec(list.begin(), list.end());
		max_num = std::min(max_num, vec.size());
		std::partial_sort(vec.begin(), vec.begin() + max_num, vec.end(),
				[](const auto& a, const auto& b)
				{ return (a.second == b.second) ? (a.first < b.first) : (a.second > b.second); }
		);
		vec.resize(max_num);
		return vec;
	}

	// Return numbers of items with the same integer values of method
	NumbersByIntegers numbersByIntegers(DataMethodReturningInteger method) const
	{
		NumbersByIntegers list;
		for (const auto& data : _data_list) {
			++list[(data.*method)()];
		}
		return list;
	}

	// Return numbers of items with the same integer values of method with condition
	NumbersByIntegers numbersByIntegers(DataMethodReturningInteger method,
			DataMethodReturningBool condition, bool condition_on) const
	{
		NumbersByIntegers list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			++list[(data.*method)()];
		}
		return list;
	}

	// Return map of <method_key, method_val> integer values
	NumbersByIntegers numbersByIntegers(DataMethodReturningInteger method_key,
			DataMethodReturningInteger method_val) const
	{
		NumbersByIntegers list;
		for (const auto& data : _data_list) {
			list[(data.*method_key)()] += (data.*method_val)();
		}
		return list;
	}

	// Return map of <method_key, method_val> integer values with condition
	NumbersByIntegers numbersByIntegers(DataMethodReturningInteger method_key,
			DataMethodReturningInteger method_val,
			DataMethodReturningBool condition, bool condition_on) const
	{
		NumbersByIntegers list;
		for (const auto& data : _data_list) {
			if (condition_on && !(data.*condition)()) { continue; }
			list[(data.*method_key)()] += (data.*method_val)();
		}
		return list;
	}

	enum class RangeTypes
	{
		Discrete,
		Linear,
		LinearWithMin,
		LinearWithMax,
	};
	// Standard helper for functions, whose need to count
	// number of items in _data_list by some criteria
	// and return in container like a std::map<QString, uint32_t>
	// funcIn - lambda to extract input data (must return uint32_t or std::pair<uint32_t,uint32_t>)
	// funcAdd - lambda to calculate the added value (must return uint32_t)
	// funcOut - lambda to create key for list (must return QString)
	// funcCondition - lambda to check data validity condition (must return bool)
	template<typename FuncIn, typename FuncAdd, typename FuncOut, typename FuncCondition>
	NumbersByStrings numbersInRange(uint32_t step,
			RangeTypes range_type, uint32_t required_min, uint32_t required_max,
			FuncIn&& funcIn, FuncAdd&& funcAdd, FuncOut&& funcOut, FuncCondition&& funcCondition) const
	{
		using InType = std::invoke_result_t<FuncIn&, const T&>;
		NumbersByStrings list;
		uint32_t real_min = Global::undefined_value, real_max = Global::undefined_value;
		for (const auto& data : _data_list) {
			if (!funcCondition(data)) { continue; }
			if constexpr (std::is_same_v<InType, uint32_t>) {
				auto val = funcIn(data);
				Helper::checkMinMax(val, &real_min, &real_max);
				if ((range_type == RangeTypes::LinearWithMin) && (val < required_min)) {
					list[QStringLiteral("&lt;%1").arg(required_min)] += funcAdd(data, val);
				} else if ((range_type == RangeTypes::LinearWithMax) && (val >= required_max)) {
					list[QStringLiteral("%1+").arg(required_max)] += funcAdd(data, val);
				} else {
					list[funcOut(val, step)] += funcAdd(data, val);
				}
			} else if constexpr (std::is_same_v<InType, std::pair<uint32_t, uint32_t>>) {
				auto [val_min, val_max] = funcIn(data);
				Helper::checkMin(val_min, &real_min);
				Helper::checkMax(val_max, &real_max);
				if ((val_min == Global::undefined_value) || (val_max == Global::undefined_value)) {
					list[funcOut(Global::undefined_value, step)] += funcAdd(data, Global::undefined_value);
				} else {
					val_min = (val_min / step) * step;
					val_max = (val_max / step) * step;
					for (uint32_t val = val_min; val <= val_max; val += step) {
						if ((range_type == RangeTypes::LinearWithMin) && (val < required_min)) {
							list[QStringLiteral("&lt;%1").arg(required_min)] += funcAdd(data, val);
						} else if ((range_type == RangeTypes::LinearWithMax) && (val >= required_max)) {
							list[QStringLiteral("%1+").arg(required_max)] += funcAdd(data, val);
						} else {
							list[funcOut(val, step)] += funcAdd(data, val);
						}
					}
				}
			}
		}
		if (range_type != RangeTypes::Discrete) {
			if (range_type == RangeTypes::LinearWithMin) { real_min = required_min; }
			if (range_type == RangeTypes::LinearWithMax) { real_max = required_max; }
			real_min = (real_min / step) * step;
			real_max = (real_max / step) * step;
			for (uint32_t val = real_min; val < real_max; val += step) {
				list.try_emplace(funcOut(val, step), 0);
			}
			if (range_type == RangeTypes::LinearWithMax) {
				list.try_emplace(QStringLiteral("%1+").arg(real_max), 0);
			}
		}
		return list;
	}
	// Same as above, but with trivial funcCondition
	template<typename FuncIn, typename FuncAdd, typename FuncOut>
	NumbersByStrings numbersInRange(uint32_t step,
			RangeTypes range_type, uint32_t required_min, uint32_t required_max,
			FuncIn&& funcIn, FuncAdd&& funcAdd, FuncOut&& funcOut) const
	{
		return numbersInRange(step, range_type, required_min, required_max,
				std::forward<FuncIn>(funcIn),
				std::forward<FuncAdd>(funcAdd),
				std::forward<FuncOut>(funcOut),
				[](const T&)->bool { return true; }
		);
	}
	// Same as above, but with trivial funcAdd and funcCondition
	template<typename FuncIn, typename FuncOut>
	NumbersByStrings numbersInRange(uint32_t step,
			RangeTypes range_type, uint32_t required_min, uint32_t required_max,
			FuncIn&& funcIn, FuncOut&& funcOut) const
	{
		return numbersInRange(step, range_type, required_min, required_max,
				std::forward<FuncIn>(funcIn),
				[](const T&, uint32_t)->uint32_t { return 1; },
				std::forward<FuncOut>(funcOut),
				[](const T&)->bool { return true; }
		);
	}

protected:
	ListContainer _data_list;
};

} // namespace Base
