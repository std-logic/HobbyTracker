#pragma once

#include <gui/base/widgets/BaseWidgetTree.h>

namespace Bike
{

class TripList;

class WidgetTripList : public Base::WidgetTree
{
	Q_OBJECT
public:
	explicit WidgetTripList(QWidget* parent = nullptr);
	~WidgetTripList() = default;

	template<typename T>
	inline void setPhotoDir(T&& photo_dir)
	{ _photo_dir = std::forward<T>(photo_dir); }

	void update(const TripList& trip_list);

signals:

private:
	void showSimple(const TripList& trip_list);
	void showByCountries(const TripList& trip_list);

private:
	static const int WIDTH_DATE = 180;
	static const int WIDTH_COUNT = 50;
	static const int WIDTH_TIME = 100;
	static const int WIDTH_DIST = 100;
	static const int WIDTH_COUNTRIES = 200;
	static const int WIDTH_PLACES = 0; // stretched
	static const int WIDTH_PHOTOS = 30;

	QString _photo_dir;
};

} // namespace Bike
