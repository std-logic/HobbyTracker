#pragma once

#include <common/Global.h>
#include <common/Helper.h>

#include <gui/base/data/BaseData.h>

namespace Books
{

class Data : public Base::Data
{
	Q_DECLARE_TR_FUNCTIONS(Data)
public:
	Data() = default;

	void clear()
	{ *this = Data(); }

	inline QString id() const override
	{ return authorsAndTitleTr(); }

	template<typename T>
	inline void setAuthorsTr(T&& authors_tr)
	{ _authors_tr = std::forward<T>(authors_tr); }
	inline void setAuthorsTrFromString(const QString& str, const QString& delimiter = ", ")
	{ _authors_tr = str.split(delimiter, Qt::SkipEmptyParts); }
	inline QStringList authorsTr() const
	{ return _authors_tr; }
	inline QString authorTr(size_t index) const
	{ return _authors_tr[index]; }
	inline QString authorsTrToString(const QString& delimiter = ", ") const
	{ return _authors_tr.join(delimiter); }

	template<typename T>
	inline void setAuthorsOrig(T&& authors_orig)
	{ _authors_orig = std::forward<T>(authors_orig); }
	inline void setAuthorsOrigFromString(const QString& str, const QString& delimiter = ", ")
	{ _authors_orig = str.split(delimiter, Qt::KeepEmptyParts); } // keep, because it may be empty
	inline QStringList authorsOrig() const
	{ return _authors_orig; }
	inline QString authorOrig(size_t index) const
	{ return _authors_orig[index]; }
	inline QString authorsOrigToString(const QString& delimiter = ", ") const
	{ return _authors_orig.join(delimiter); }
	inline bool isAuthorsOrigEmpty() const
	{
		for (const auto& author_orig : _authors_orig) {
			if (!author_orig.isEmpty()) {
				return false;
			}
		}
		return true;
	}

	inline size_t authorsNum() const
	{ return std::min(_authors_tr.size(), _authors_orig.size()); }
	inline QStringList authors() const
	{
		QStringList list_of_authors;
		for (size_t i = 0; i < authorsNum(); ++i) {
			list_of_authors.append(Helper::fullTrAndOrigString(_authors_tr[i], _authors_orig[i]));
		}
		return list_of_authors;
	}
	inline QString author(size_t index) const
	{ return Helper::fullTrAndOrigString(_authors_tr[index], _authors_orig[index]); }
	inline QString coauthors(const QString& one_of_authors) const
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

	template<typename T>
	inline void setTitleTr(T&& title_tr)
	{ _title_tr = std::forward<T>(title_tr); }
	inline QString titleTr() const
	{ return _title_tr; }

	template<typename T>
	inline void setTitleOrig(T&& title_orig)
	{ _title_orig = std::forward<T>(title_orig); }
	inline QString titleOrig() const
	{ return _title_orig; }

	inline QString title() const
	{ return Helper::fullTrAndOrigString(_title_tr, _title_orig); }

	inline QString authorsAndTitleTr() const
	{ return QStringLiteral("%1 - %2").arg(authorsTrToString(), _title_tr); }
	inline QString authorsAndTitleOrig() const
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
	inline bool isAuthorsAndTitleOrigEmpty() const
	{ return isAuthorsOrigEmpty() && _title_orig.isEmpty(); }
	inline QString authorsAndTitle() const
	{
		QString res = authorsAndTitleTr();
		if (!isAuthorsAndTitleOrigEmpty()) {
			res += " (";
			res += authorsAndTitleOrig();
			res += ")";
		}
		return res;
	}

	template<typename T>
	inline void setGenre(T&& genre)
	{ _genre = std::forward<T>(genre); }
	inline QString genre() const
	{ return _genre; }

	inline void setYear(uint32_t year)
	{ _year = year; }
	inline uint32_t year() const
	{ return _year; }
	QString yearString() const
	{ return Helper::yearString(_year); }

	inline void setRating(uint32_t rating)
	{ _rating = rating; }
	inline uint32_t rating() const
	{ return _rating; }

	QString summaryString() const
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
		text += Helper::htmlTableRow(tr("Год"), yearString());
		text += Helper::htmlTableRow(tr("Оценка"), QString::number(_rating));
		text += Helper::htmlTableEnd();
		return text;
	}

	bool operator==(const Data& other) const noexcept = default;

private:
	QStringList _authors_tr;
	QStringList _authors_orig;
	QString _title_tr;
	QString _title_orig;
	QString _genre;
	uint32_t _year = Global::undefined_value;
	uint32_t _rating = Global::undefined_value;
};

} // namespace Books
