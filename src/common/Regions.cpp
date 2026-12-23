#include "Regions.h"
#include "Helper.h"

#include <storage/Storage.h>
#include <storage/csv/CsvData.h>
#include <storage/csv/CsvSettings.h>

void Regions::init()
{
	Csv::Settings csv_settings;
	csv_settings.setFileName(0, ":/regions/regions/regions.csv");
	auto csv_data = Storage::readCsv(0, csv_settings);

	for (const auto& line : csv_data) {
		int line_size = line.size();
		if (CLMN_COUNTRY < line_size) {
			QString country = line[CLMN_COUNTRY];
			CountryData data;

			if (CLMN_CODE < line_size) {
				data.code = line[CLMN_CODE];
				if (!data.code.isEmpty()) {
					data.icon = QIcon(data.flagIconPath());
				}
			}
			if (CLMN_REGIONS < line_size) {
				data.region = line[CLMN_REGIONS];
			}
			if (CLMN_FORMER < line_size) {
				data.is_former = (line[CLMN_FORMER] == "+");
			}
			if (CLMN_UNION < line_size) {
				data.is_union = (line[CLMN_UNION] == "+");
			}
			if (CLMN_COMMENT < line_size) {
				data.comment = line[CLMN_COMMENT];
			}

			_country_data[country] = data;
			if (!data.region.isEmpty() && !data.is_former && !data.is_union) {
				_region_countries[data.region].insert(country);
				++_countries_total_num;
			}
		}
	}
}

Regions::CountryData Regions::data(const QString& country)
{
	return	_country_data.contains(country) ?
			_country_data[country] :
			CountryData();
}

QIcon Regions::icon(const QString& country)
{
	return	_country_data.contains(country) ?
			_country_data[country].icon :
			QIcon();
}

QString Regions::region(const QString& country)
{
	return	_country_data.contains(country) ?
			_country_data[country].region :
			tr("Неизвестный");
}

QString Regions::comment(const QString& country)
{
	return	_country_data.contains(country) ?
			_country_data[country].comment :
			QStringLiteral("");
}

bool Regions::isFormer(const QString& country)
{
	return	_country_data.contains(country) ?
			_country_data[country].is_former :
			false;
}

bool Regions::isUnion(const QString& country)
{
	return	_country_data.contains(country) ?
			_country_data[country].is_union :
			false;
}

QStringList Regions::missingCountries(const QString& region,
		const std::unordered_set<QString>& present_countries)
{
	QStringList out;
	const auto& region_countries = _region_countries[region];
	for (const auto& country : region_countries) {
		if (!present_countries.contains(country)) {
			out.append(country);
		}
	}
	return out;
}

QString Regions::progress(const QString& region,
		const std::unordered_set<QString>& present_countries)
{
	int present_num = present_countries.size(), former_num = 0, union_num = 0, unknown_num = 0;
	for (const auto& country : present_countries) {
		if (_country_data.contains(country)) {
			const auto& data = _country_data[country];
			if (data.is_former || data.is_union) {
				--present_num;
				if (data.is_former) { ++former_num; }
				if (data.is_union) { ++union_num; }
			}
		} else {
			--present_num;
			++unknown_num;
		}
	}

	const int w = 130;
	QString text = Helper::htmlTableStart();

	if ((present_num > 0) && _region_countries.contains(region)) {
		auto percent_str = Helper::percentString(present_num, _region_countries[region].size());
		text += Helper::htmlTableRow(tr("Всего стран"), percent_str, w);
	}

	if (former_num > 0) {
		text += Helper::htmlTableRow(tr("Исчезнувших"), QString::number(former_num), w);
	}

	if (union_num > 0) {
		text += Helper::htmlTableRow(tr("Объединений"), QString::number(union_num), w);
	}

	if (unknown_num > 0) {
		text += Helper::htmlTableRow(tr("Неизвестных стран"), QString::number(unknown_num), w);
	}

	text += Helper::htmlTableEnd();

	const auto missing_countries = missingCountries(region, present_countries);
	if (!missing_countries.isEmpty()) {
		text += "<br><br>";
		text += Helper::htmlColorGray(tr("Остались:"));
		int cnt = 0;
		for (const auto& country : missing_countries) {
			if (++cnt > 30) { text += "<br>..."; break; }
			text += "<br>" + country;
		}
	}

	return text;
}

QString Regions::progress(const std::unordered_set<QString>& present_countries)
{
	int present_num = present_countries.size(), former_num = 0, union_num = 0, unknown_num = 0;
	std::unordered_map<QString, int> present_num_by_regions;
	for (const auto& country : present_countries) {
		if (_country_data.contains(country)) {
			const auto& data = _country_data[country];
			if (data.is_former || data.is_union) {
				--present_num;
				if (data.is_former) { ++former_num; }
				if (data.is_union) { ++union_num; }
			} else {
				++present_num_by_regions[data.region];
			}
		} else {
			--present_num;
			++unknown_num;
		}
	}

	const int w = 130;
	QString text = Helper::htmlTableStart();

	auto percent_str = Helper::percentString(present_num, _countries_total_num);
	text += Helper::htmlTableRow(tr("Всего стран"), percent_str, w);

	for (const auto& [region, countries] : _region_countries) {
		int present_region_num = present_num_by_regions[region];
		if (present_region_num > 0) {
			int total_region_num = countries.size();
			percent_str = Helper::percentString(present_region_num, total_region_num);
			text += Helper::htmlTableRow(region, percent_str, w);
		}
	}

	if (former_num > 0) {
		text += Helper::htmlTableRow(tr("Исчезнувших"), QString::number(former_num), w);
	}

	if (union_num > 0) {
		text += Helper::htmlTableRow(tr("Объединений"), QString::number(union_num), w);
	}

	if (unknown_num > 0) {
		text += Helper::htmlTableRow(tr("Неизвестных"), QString::number(unknown_num), w);
	}

	text += Helper::htmlTableEnd();

	return text;
}
