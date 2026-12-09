#include "BooksDataConverter.h"
#include "BooksDataList.h"

#include <storage/csv/CsvData.h>

QStringList Books::DataConverter::getDefaultCsvHeader()
{
	QStringList header(NUM_OF_COLUMNS);

	header[CLMN_AUTHOR_TR]		= tr("Автор");
	header[CLMN_AUTHOR_ORIG]	= tr("Автор (ориг.)");
	header[CLMN_TITLE_TR]		= tr("Название");
	header[CLMN_TITLE_ORIG]		= tr("Название (ориг.)");
	header[CLMN_GENRE]			= tr("Жанр");
	header[CLMN_YEAR]			= tr("Год");
	header[CLMN_RATING]			= tr("Оценка");
	header[CLMN_TAGS]			= tr("Теги");

	return header;
}

Books::DataList Books::DataConverter::conv(const Csv::Data& csv_data)
{
	DataList data_list;
	bool conv_ok;

	for (const auto& line : csv_data) {
		int line_size = line.size();
		Data data;

		if (CLMN_AUTHOR_TR < line_size) {
			data.setAuthorsTrFromString(line[CLMN_AUTHOR_TR], QStringLiteral("|"));
		}
		if (CLMN_AUTHOR_ORIG < line_size) {
			data.setAuthorsOrigFromString(line[CLMN_AUTHOR_ORIG], QStringLiteral("|"));
		}
		if (CLMN_TITLE_TR < line_size) {
			data.setTitleTr(line[CLMN_TITLE_TR]);
		}
		if (CLMN_TITLE_ORIG < line_size) {
			data.setTitleOrig(line[CLMN_TITLE_ORIG]);
		}
		if (CLMN_GENRE < line_size) {
			data.setGenre(line[CLMN_GENRE]);
		}
		if (CLMN_YEAR < line_size) {
			auto year = line[CLMN_YEAR].toUInt(&conv_ok);
			if (conv_ok) { data.setYear(year); }
		}
		if (CLMN_RATING < line_size) {
			auto rating = line[CLMN_RATING].toUInt(&conv_ok);
			if (conv_ok) { data.setRating(rating); }
		}
		if (CLMN_TAGS < line_size) {
			data.setTagsFromString(line[CLMN_TAGS], QStringLiteral("|"));
		}

		data_list.add(data);
	}

	return data_list;
}

Csv::Data Books::DataConverter::conv(const DataList& data_list)
{
	Csv::Data csv_data;

	for (const auto& data : data_list) {
		QStringList line(NUM_OF_COLUMNS);

		line[CLMN_AUTHOR_TR]	= data.authorsTrToString(QStringLiteral("|"));
		line[CLMN_AUTHOR_ORIG]	= data.authorsOrigToString(QStringLiteral("|"));
		line[CLMN_TITLE_TR]		= data.titleTr();
		line[CLMN_TITLE_ORIG]	= data.titleOrig();
		line[CLMN_GENRE]		= data.genre();
		line[CLMN_YEAR]			= QString::number(data.year());
		line[CLMN_RATING]		= QString::number(data.rating());
		line[CLMN_TAGS]			= data.tagsToString(QStringLiteral("|"));

		csv_data.push_back(line);
	}

	return csv_data;
}
