#pragma once

#include <gui/base/widgets/BaseWidgetTree.h>

namespace Trips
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

	void update(const DataList& data_list);

signals:

private:
	void showByYears(const DataList& data_list);
	void showByRegions(const DataList& data_list);
	void showByCountries(const DataList& data_list);
	void showByCities(const DataList& data_list);
	void showByCitiesNum(const DataList& data_list);
	void showByTags(const DataList& data_list);
	void showPlacesTree(const DataList& data_list);
	void showSimple(const DataList& data_list);

private:
	static const int WIDTH_DATE_SMALL = 200;
	static const int WIDTH_DATE_BIG = 300;
	static const int WIDTH_COUNT = 50;
	static const int WIDTH_TIME = 50;
	static const int WIDTH_POINTS = 0; // stretched
	static const int WIDTH_PHOTOS = 30;

	QString _photo_dir;
};

} // namespace Trips
