#include "BooksWidgetDataList.h"
#include "../common/BooksCommon.h"
#include "../data/BooksDataList.h"

#include <gui/base/widgets/BaseWidgetTreeItem.h>

Books::WidgetDataList::WidgetDataList(QWidget* parent)
	: Base::WidgetTree{parent}
{
}

void Books::WidgetDataList::update(const DataList& data_list)
{
	clear();
	setRootIsDecorated(static_cast<DataListViewModes>(_view_mode) != DataListViewModes::Simple);
	switch (static_cast<DataListViewModes>(_view_mode)) {
		case DataListViewModes::ByAuthors:		showByAuthors(data_list);		break;
		case DataListViewModes::ByGenres:		showByGenres(data_list);		break;
		case DataListViewModes::ByTags:			showByTags(data_list);			break;
		case DataListViewModes::ByDecades:		showByDecades(data_list);		break;
		case DataListViewModes::ByCenturies:	showByCenturies(data_list);		break;
		case DataListViewModes::ByRatings:		showByRatings(data_list);		break;
		case DataListViewModes::Simple:			showSimple(data_list);			break;
		default: return;
	}
	updateSearch();
}

void Books::WidgetDataList::showByAuthors(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_COUNT, CLMN_GENRE, CLMN_YEAR, CLMN_RATING};
	setSearchColumns({CLMN_TITLE, CLMN_GENRE});
	initColumns({tr("Автор / Название"), tr("К-во"), tr("Жанр"), tr("Год"), tr("Оценка")},
				{WIDTH_TITLE, WIDTH_COUNT, WIDTH_GENRE, WIDTH_YEAR, WIDTH_RATING});
	initSorting(CLMN_TITLE);

	auto books_by_authors = data_list.booksByAuthors();

	for (const auto& [author, books] : books_by_authors) {
		auto item_author = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_author->setText(CLMN_TITLE, author);
		item_author->setNumb(CLMN_COUNT, books.size());
		item_author->setText(CLMN_YEAR, Helper::yearString(books));

		for (const auto book : books) {
			auto item_book = new Base::WidgetTreeItem(item_author);
			if (book->authorsNum() == 1) {
				item_book->setText(CLMN_TITLE, book->title());
			} else {
				item_book->setText(CLMN_TITLE, book->title() +
						tr(" • совместно с ") + book->coauthors(author));
			}
			item_book->setText(CLMN_GENRE, book->genre());
			item_book->setText(CLMN_YEAR, book->yearString());
			item_book->setRating(CLMN_RATING, book->rating());
			item_book->setHoveredToolTip(book->summaryString());
			item_book->setId(book->id());
		}
	}
}

void Books::WidgetDataList::showByGenres(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_COUNT, CLMN_YEAR, CLMN_RATING};
	setSearchColumns({CLMN_TITLE});
	initColumns({tr("Жанр / Автор - Название"), tr("К-во"), tr("Год"), tr("Оценка")},
				{WIDTH_TITLE, WIDTH_COUNT, WIDTH_YEAR, WIDTH_RATING});
	initSorting(CLMN_TITLE);

	auto books_by_genres = data_list.booksByGenres();

	for (const auto& [genre, books] : books_by_genres) {
		auto item_genre = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_genre->setText(CLMN_TITLE, genre);
		item_genre->setNumb(CLMN_COUNT, books.size());
		item_genre->setText(CLMN_YEAR, Helper::yearString(books));

		for (const auto book : books) {
			auto item_book = new Base::WidgetTreeItem(item_genre);
			item_book->setText(CLMN_TITLE, book->authorsAndTitle());
			item_book->setText(CLMN_YEAR, book->yearString());
			item_book->setRating(CLMN_RATING, book->rating());
			item_book->setHoveredToolTip(book->summaryString());
			item_book->setId(book->id());
		}
	}
}

void Books::WidgetDataList::showByTags(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_COUNT, CLMN_GENRE, CLMN_YEAR, CLMN_RATING};
	setSearchColumns({CLMN_TITLE, CLMN_GENRE});
	initColumns({tr("Тег / Автор - Название"), tr("К-во"), tr("Жанр"), tr("Год"), tr("Оценка")},
				{WIDTH_TITLE, WIDTH_COUNT, WIDTH_GENRE, WIDTH_YEAR, WIDTH_RATING});
	initSorting(CLMN_TITLE);

	auto books_by_tags = data_list.booksByTags();

	for (const auto& [tag, books] : books_by_tags) {
		auto item_tag = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_tag->setText(CLMN_TITLE, tag);
		item_tag->setNumb(CLMN_COUNT, books.size());
		item_tag->setText(CLMN_YEAR, Helper::yearString(books));

		for (const auto book : books) {
			auto item_book = new Base::WidgetTreeItem(item_tag);
			item_book->setText(CLMN_TITLE, book->authorsAndTitle());
			item_book->setText(CLMN_GENRE, book->genre());
			item_book->setText(CLMN_YEAR, book->yearString());
			item_book->setRating(CLMN_RATING, book->rating());
			item_book->setHoveredToolTip(book->summaryString());
			item_book->setId(book->id());
		}
	}
}

void Books::WidgetDataList::showByDecades(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_COUNT, CLMN_GENRE, CLMN_YEAR, CLMN_RATING};
	setSearchColumns({CLMN_TITLE, CLMN_GENRE});
	initColumns({tr("Десятилетие / Автор - Название"), tr("К-во"), tr("Жанр"), tr("Год"), tr("Оценка")},
				{WIDTH_TITLE, WIDTH_COUNT, WIDTH_GENRE, WIDTH_YEAR, WIDTH_RATING});
	initSorting(CLMN_TITLE);

	auto books_by_years = data_list.booksByYears(10);

	for (const auto& [decade, books] : books_by_years) {
		auto item_decade = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_decade->setText(CLMN_TITLE, decade);
		item_decade->setNumb(CLMN_COUNT, books.size());
		item_decade->setText(CLMN_YEAR, Helper::yearString(books));

		for (const auto book : books) {
			auto item_book = new Base::WidgetTreeItem(item_decade);
			item_book->setText(CLMN_TITLE, book->authorsAndTitle());
			item_book->setText(CLMN_GENRE, book->genre());
			item_book->setText(CLMN_YEAR, book->yearString());
			item_book->setRating(CLMN_RATING, book->rating());
			item_book->setHoveredToolTip(book->summaryString());
			item_book->setId(book->id());
		}
	}
}

void Books::WidgetDataList::showByCenturies(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_COUNT, CLMN_GENRE, CLMN_YEAR, CLMN_RATING};
	setSearchColumns({CLMN_TITLE, CLMN_GENRE});
	initColumns({tr("Столетие / Автор - Название"), tr("К-во"), tr("Жанр"), tr("Год"), tr("Оценка")},
				{WIDTH_TITLE, WIDTH_COUNT, WIDTH_GENRE, WIDTH_YEAR, WIDTH_RATING});
	initSorting(CLMN_TITLE);

	auto books_by_years = data_list.booksByYears(100);

	for (const auto& [century, books] : books_by_years) {
		auto item_century = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_century->setText(CLMN_TITLE, century);
		item_century->setNumb(CLMN_COUNT, books.size());
		item_century->setText(CLMN_YEAR, Helper::yearString(books));

		for (const auto book : books) {
			auto item_book = new Base::WidgetTreeItem(item_century);
			item_book->setText(CLMN_TITLE, book->authorsAndTitle());
			item_book->setText(CLMN_GENRE, book->genre());
			item_book->setText(CLMN_YEAR, book->yearString());
			item_book->setRating(CLMN_RATING, book->rating());
			item_book->setHoveredToolTip(book->summaryString());
			item_book->setId(book->id());
		}
	}
}

void Books::WidgetDataList::showByRatings(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_COUNT, CLMN_GENRE, CLMN_YEAR};
	setSearchColumns({CLMN_TITLE, CLMN_GENRE});
	initColumns({tr("Оценка / Автор - Название"), tr("К-во"), tr("Жанр"), tr("Год")},
				{WIDTH_TITLE, WIDTH_COUNT, WIDTH_GENRE, WIDTH_YEAR});
	initSorting(CLMN_TITLE);

	auto books_by_ratings = data_list.booksByRatings();

	for (const auto& [rating, books] : books_by_ratings) {
		auto item_rating = new Base::WidgetTreeItem(this, Helper::ratingColor(rating));
		item_rating->setNumb(CLMN_TITLE, rating);
		item_rating->setNumb(CLMN_COUNT, books.size());
		item_rating->setText(CLMN_YEAR, Helper::yearString(books));

		for (const auto book : books) {
			auto item_book = new Base::WidgetTreeItem(item_rating);
			item_book->setText(CLMN_TITLE, book->authorsAndTitle());
			item_book->setText(CLMN_GENRE, book->genre());
			item_book->setText(CLMN_YEAR, book->yearString());
			item_book->setHoveredToolTip(book->summaryString());
			item_book->setId(book->id());
		}
	}
}

void Books::WidgetDataList::showSimple(const DataList& data_list)
{
	enum Columns {CLMN_TITLE, CLMN_GENRE, CLMN_YEAR, CLMN_RATING};
	setSearchColumns({CLMN_TITLE, CLMN_GENRE});
	initColumns({tr("Автор - Название"), tr("Жанр"), tr("Год"), tr("Оценка")},
				{WIDTH_TITLE, WIDTH_GENRE, WIDTH_YEAR, WIDTH_RATING});
	initSorting(CLMN_TITLE);

	for (const auto& book : data_list) {
		auto item_book = new Base::WidgetTreeItem(this);
		item_book->setText(CLMN_TITLE, book.authorsAndTitle());
		item_book->setText(CLMN_GENRE, book.genre());
		item_book->setText(CLMN_YEAR, book.yearString());
		item_book->setRating(CLMN_RATING, book.rating());
		item_book->setHoveredToolTip(book.summaryString());
		item_book->setId(book.id());
	}
}
