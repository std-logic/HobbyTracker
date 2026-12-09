#include "BooksDataList.h"

#include <unordered_set>

Books::DataList::Summary Books::DataList::summary() const
{
	Summary sum;
	std::unordered_set<QString> list_of_authors, list_of_genres, list_of_tags;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.authorsNum(); ++i) {
			list_of_authors.insert(data.author(i));
		}
		list_of_genres.insert(data.genre());
		for (size_t i = 0; i < data.tagsNum(); ++i) {
			list_of_tags.insert(data.tag(i));
		}
		Helper::checkMinMax(data.year(), &sum.min_year, &sum.max_year);
		sum.rating += data.rating();
	}
	sum.authors_num = list_of_authors.size();
	sum.books_num = _data_list.size();
	sum.genres_num = list_of_genres.size();
	sum.tags_num = list_of_tags.size();
	if (sum.books_num) { sum.rating /= sum.books_num; }
	return sum;
}

void Books::DataList::sort()
{
	std::ranges::stable_sort(_data_list, {}, [](const Data& data) {
		return std::make_tuple(data.authorsTr(), data.year());
	});
}

Books::DataList::SublistsByStrings Books::DataList::booksByAuthors() const
{
	return sublistsByStrings(&Data::authors);
}

Books::DataList::NumbersByStringsVec Books::DataList::numbersByAuthors(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::authorsTr), max_num);
}

Books::DataList::ListOfStrings Books::DataList::listOfAuthorsTr() const
{
	return listOfStrings(&Data::authorsTr);
}

Books::DataList::ListOfStrings Books::DataList::listOfAuthorsOrig() const
{
	return listOfStrings(&Data::authorsOrig);
}

QString Books::DataList::findAuthorOrigByTr(const QString& author_tr) const
{
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.authorsNum(); ++i) {
			if (author_tr == data.authorTr(i)) {
				return data.authorOrig(i);
			}
		}
	}
	return QString();
}

Books::DataList::SublistsByStrings Books::DataList::booksByGenres() const
{
	return sublistsByStrings(&Data::genre);
}

Books::DataList::NumbersByStringsVec Books::DataList::numbersByGenres(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::genre), max_num);
}

Books::DataList::ListOfStrings Books::DataList::listOfGenres() const
{
	return listOfStrings(&Data::genre);
}

Books::DataList::SublistsByStrings Books::DataList::booksByTags() const
{
	return sublistsByStrings(&Data::tags);
}

Books::DataList::NumbersByStringsVec Books::DataList::numbersByTags(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::tags), max_num);
}

Books::DataList::ListOfStrings Books::DataList::listOfTags() const
{
	return listOfStrings(&Data::tags);
}

Books::DataList::SublistsByStrings Books::DataList::booksByYears(uint32_t step) const
{
	return sublistsByEpochStrings(&Data::year, step);
}

Books::DataList::NumbersByStrings Books::DataList::numbersByYears(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.year(); },
			[](uint32_t val, uint32_t step) { return Helper::epochString(val, step); });
}

Books::DataList::SublistsByIntegers Books::DataList::booksByRatings() const
{
	return sublistsByIntegers(&Data::rating);
}

Books::DataList::NumbersByIntegers Books::DataList::numbersByRatings() const
{
	return numbersByIntegers(&Data::rating);
}
