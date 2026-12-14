#include "TripsDataConverter.h"
#include "TripsDataList.h"

#include <storage/csv/CsvData.h>

QStringList Trips::DataConverter::getDefaultCsvHeader()
{
	QStringList header(NUM_OF_COLUMNS);

	header[CLMN_DATE_START]		= tr("Старт");
	header[CLMN_DATE_END]		= tr("Финиш");
	header[CLMN_TIME]			= tr("Дней");
	header[CLMN_TAGS]			= tr("Теги");
	header[CLMN_PHOTO_LINK]		= tr("Фото");
	header[CLMN_POINT_FIRST]	= tr("Точки...");

	return header;
}

Trips::DataList Trips::DataConverter::conv(const Csv::Data& csv_data)
{
	DataList data_list;
	bool conv_ok;

	for (const auto& line : csv_data) {
		int line_size = line.size();
		Data data;

		if (CLMN_DATE_START < line_size) {
			data.setDateStart(line[CLMN_DATE_START]);
		}
		if (CLMN_DATE_END < line_size) {
			data.setDateEnd(line[CLMN_DATE_END]);
		}
		if (CLMN_TIME < line_size) {
			auto time = line[CLMN_TIME].toUInt(&conv_ok);
			if (conv_ok) { data.setTime(time); }
		}
		if (CLMN_TAGS < line_size) {
			data.setTagsFromString(line[CLMN_TAGS], QStringLiteral("|"));
		}
		if (CLMN_PHOTO_LINK < line_size) {
			data.setPhotoLink(line[CLMN_PHOTO_LINK]);
		}
		for (int i = CLMN_POINT_FIRST; i < line_size; ++i) {
			data.addPointFromString(line[i], QStringLiteral("|"));
		}

		data_list.add(data);
	}

	return data_list;
}

Csv::Data Trips::DataConverter::conv(const DataList& data_list)
{
	Csv::Data csv_data;

	for (const auto& data : data_list) {
		QStringList line(NUM_OF_COLUMNS + data.pointsNum() - 1);

		line[CLMN_DATE_START]	= data.dateStart();
		line[CLMN_DATE_END]		= data.dateEnd();
		line[CLMN_TIME]			= QString::number(data.time());
		line[CLMN_TAGS]			= data.tagsToString(QStringLiteral("|"));
		line[CLMN_PHOTO_LINK]	= data.photoLink();
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			line[CLMN_POINT_FIRST + i] = data.pointToString(i, QStringLiteral("|"));
		}

		csv_data.push_back(line);
	}

	return csv_data;
}
