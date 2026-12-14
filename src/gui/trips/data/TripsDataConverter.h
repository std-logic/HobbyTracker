#pragma once

#include <QStringList>
#include <QCoreApplication>

namespace Csv
{
class Data;
}

namespace Trips
{

class DataList;

class DataConverter
{
	Q_DECLARE_TR_FUNCTIONS(DataConverter)
public:
	DataConverter() = delete;

	static QStringList getDefaultCsvHeader();

	static DataList conv(const Csv::Data& csv_data);
	static Csv::Data conv(const DataList& data_list);

private:
	enum Columns
	{
		CLMN_DATE_START,
		CLMN_DATE_END,
		CLMN_TIME,
		CLMN_TAGS,
		CLMN_PHOTO_LINK,
		CLMN_POINT_FIRST,
		NUM_OF_COLUMNS
	};
};

} // namespace Trips
