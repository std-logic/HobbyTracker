#pragma once

#include <gui/base/widgets/BaseWidgetTree.h>

namespace Base
{
class ExtraList;
}

namespace Concerts
{

class DataList;

class WidgetDataList : public Base::WidgetTree
{
	Q_OBJECT
public:
	explicit WidgetDataList(QWidget* parent = nullptr);
	~WidgetDataList() = default;

	template<typename T>
	inline void setPhotoDir(T&& photo_dir)
	{ _photo_dir = std::forward<T>(photo_dir); }

	void update(const DataList& data_list, const Base::ExtraList& extra_list);

public slots:
	void setFavoritesState(Qt::CheckState state);

signals:

private:
	void showByYears(const DataList& data_list);
	void showByArtists(const DataList& data_list, const Base::ExtraList& extra_list);
	void showByTags(const DataList& data_list, const Base::ExtraList& extra_list);
	void showByCountries(const DataList& data_list);
	void showByCities(const DataList& data_list);
	void showByPlaces(const DataList& data_list, const Base::ExtraList& extra_list);
	void showPlacesTree(const DataList& data_list, const Base::ExtraList& extra_list);
	void showSimple(const DataList& data_list);

private:
	static const int WIDTH_DATE_SMALL = 150;
	static const int WIDTH_DATE_MEDIUM = 280;
	static const int WIDTH_DATE_BIG = 400;
	static const int WIDTH_COUNT = 50;
	static const int WIDTH_ARTISTS = 0; // stretched
	static const int WIDTH_COUNTRY = 120;
	static const int WIDTH_CITY = 170;
	static const int WIDTH_PLACE = 260;
	static const int WIDTH_PHOTOS = 30;

	QString _photo_dir;
	bool _favorites_state = false;
};

} // namespace Concerts
