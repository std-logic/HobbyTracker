#pragma once

namespace Trekking
{

enum class DataListViewModes
{
	Simple,
	ByRegions,
	ByCountries,
	ByKinds,
};

enum class ChartViewModes
{
	ByYears,
	ByRegions,
	ByCountries,
};

enum CsvFiles
{
	CsvFileData,
	NumOfCsvFiles
};

inline const char* csv_file_names[NumOfCsvFiles] =
{
	"hobby_trekking_data.csv",
};

inline const char settings_group_name[] = "trekking";

} // namespace Trekking
