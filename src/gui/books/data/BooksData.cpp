#include "BooksData.h"

QStringList Books::Data::authors() const
{
	QStringList list_of_authors;
	for (size_t i = 0; i < authorsNum(); ++i) {
		list_of_authors.append(
				Helper::fullTrAndOrigString(_authors_tr[i], _authors_orig[i])
		);
	}
	return list_of_authors;
}

QString Books::Data::coauthors(const QString& one_of_authors) const
{
	QString res;
	for (size_t i = 0; i < authorsNum(); ++i) {
		if (one_of_authors != author(i)) {
			if (!res.isEmpty()) { res += ", "; }
			res += _authors_tr[i];
		}
	}
	return res;
}

QString Books::Data::authorsAndTitleOrig() const
{
	QString res;
	for (size_t i = 0; i < authorsNum(); ++i) {
		if (i > 0) { res += ", "; }
		res += !_authors_orig[i].isEmpty() ? _authors_orig[i] : _authors_tr[i];
	}
	res += " - ";
	res += !_title_orig.isEmpty() ? _title_orig : _title_tr;
	return res;
}

QString Books::Data::authorsAndTitle() const
{
	QString res = authorsAndTitleTr();
	if (!isAuthorsAndTitleOrigEmpty()) {
		res += " (";
		res += authorsAndTitleOrig();
		res += ")";
	}
	return res;
}

QString Books::Data::summaryString() const
{
	QString text;
	text += authorsAndTitleTr();
	if (!isAuthorsAndTitleOrigEmpty()) {
		text += "<br>";
		text += Helper::htmlSecondName(authorsAndTitleOrig());
	}
	text += "<br>";
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Жанр"), _genre);
	if (!_tags.isEmpty()) {
		text += Helper::htmlTableRow(tr("Теги"), tagsToString(QStringLiteral(" • ")));
	}
	text += Helper::htmlTableRow(tr("Год"), yearString());
	text += Helper::htmlTableRow(tr("Оценка"), QString::number(_rating));
	text += Helper::htmlTableEnd();
	return text;
}
