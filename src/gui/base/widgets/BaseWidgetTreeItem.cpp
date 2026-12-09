#include "BaseWidgetTreeItem.h"

#include <common/Global.h>
#include <common/Helper.h>
#include <common/Regions.h>

#include <QTreeWidget>

Base::WidgetTreeItem::WidgetTreeItem(int type)
	: QTreeWidgetItem{type}
{
}

Base::WidgetTreeItem::WidgetTreeItem(QTreeWidget* parent, int type)
	: QTreeWidgetItem{parent, type}
{
}

Base::WidgetTreeItem::WidgetTreeItem(QTreeWidgetItem* parent, int type)
	: QTreeWidgetItem{parent, type}
{
}

Base::WidgetTreeItem::WidgetTreeItem(const QBrush& brush, int type)
	: QTreeWidgetItem{type}
{
	setBackgroundEverywhere(brush);
}

Base::WidgetTreeItem::WidgetTreeItem(QTreeWidget* parent, const QBrush& brush, int type)
	: QTreeWidgetItem{parent, type}
{
	setBackgroundEverywhere(brush);
}

Base::WidgetTreeItem::WidgetTreeItem(QTreeWidgetItem* parent, const QBrush& brush, int type)
	: QTreeWidgetItem{parent, type}
{
	setBackgroundEverywhere(brush);
}

void Base::WidgetTreeItem::setRating(int column, const QVariant& value)
{
	setNumb(column, value);
	auto rating = value.toUInt();
	setBackground(column, Helper::ratingColor(rating));
}

void Base::WidgetTreeItem::setCountry(int column, const QString& country)
{
	auto data = Regions::data(country);
	if (data.comment.isEmpty()) {
		setText(column, country);
	} else {
		setText(column, country + "*");
		setHoveredToolTip(data.comment.replace(QStringLiteral(": "), QStringLiteral(":<br>")));
	}
	if (!data.icon.isNull()) {
		setIcon(column, data.icon);
		setRightClickToolTip(data.flagFullPath(), ToolTip::Mode::Image);
	}
}

void Base::WidgetTreeItem::setPhotoLink(int column,
		const QString& photo_dir, const QString& photo_link)
{
	if (!photo_link.isEmpty()) {
		_photo_column = column;
		_photo_link = photo_dir + photo_link;
		setIcon(column, QIcon(":/icons/icons/photo_2.png"));
		setRightClickToolTip(_photo_link, ToolTip::Mode::Image);
	}
}

void Base::WidgetTreeItem::setBold(int column, bool enable)
{
	auto default_font = font(column);
	default_font.setBold(enable);
	setFont(column, default_font);
}

void Base::WidgetTreeItem::setBoldEverywhere(bool enable)
{
	for (auto column = 0; column < treeWidget()->columnCount(); ++column) {
		setBold(column, enable);
	}
}

void Base::WidgetTreeItem::setBackgroundEverywhere(const QBrush& brush)
{
	for (auto column = 0; column < treeWidget()->columnCount(); ++column) {
		setBackground(column, brush);
	}
}
