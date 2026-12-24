QT += core gui widgets charts

CONFIG += c++20

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic-errors

# disables all the APIs deprecated before Qt 6.0.0
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

TARGET = HobbyTracker
DESTDIR = $$PWD/bin
RC_FILE = $$PWD/res/HobbyTracker.rc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Automatic coping Qt libs into bin folder
# win32: CONFIG(release, debug|release) {
# QMAKE_POST_LINK += $$quote($$[QT_INSTALL_BINS]/windeployqt.exe --no-compiler-runtime $$DESTDIR)
# }

# Automatic creating rcc files from qrc
FLAGS_FILES = $$files($$PWD/res/flags/*, true)
FLAGS_QRC = $$PWD/res/HobbyTrackerFlags.qrc
FLAGS_RCC = $$DESTDIR/HobbyTrackerFlags.rcc
generate_flags_rcc.target = $$FLAGS_RCC
generate_flags_rcc.commands = $$[QT_HOST_BINS]/rcc -binary $$FLAGS_QRC -o $$FLAGS_RCC
generate_flags_rcc.depends = $$FLAGS_QRC $$FLAGS_FILES
QMAKE_EXTRA_TARGETS += generate_flags_rcc
PRE_TARGETDEPS += $$FLAGS_RCC

INCLUDEPATH += \
	src

SOURCES += \
	src/main.cpp \
	src/HobbyTracker.cpp \
	src/common/Regions.cpp \
	src/gui/MainWindow.cpp \
	src/gui/base/data/BaseExtraConverter.cpp \
	src/gui/base/data/BaseExtraList.cpp \
	src/gui/base/data/BaseSettings.cpp \
	src/gui/base/widgets/BaseButtonAdd.cpp \
	src/gui/base/widgets/BaseButtonCollapse.cpp \
	src/gui/base/widgets/BaseButtonExpand.cpp \
	src/gui/base/widgets/BaseButtonSave.cpp \
	src/gui/base/widgets/BaseButtonSettings.cpp \
	src/gui/base/widgets/BaseButtonShow.cpp \
	src/gui/base/widgets/BaseComboBox.cpp \
	src/gui/base/widgets/BaseComboEdit.cpp \
	src/gui/base/widgets/BaseEditSearch.cpp \
	src/gui/base/widgets/BaseFlowContainer.cpp \
	src/gui/base/widgets/BaseFlowItem.cpp \
	src/gui/base/widgets/BaseFlowLayout.cpp \
	src/gui/base/widgets/BaseFlowPlaceholder.cpp \
	src/gui/base/widgets/BaseFlowWithComboEdit.cpp \
	src/gui/base/widgets/BaseFlowWithLineEdit.cpp \
	src/gui/base/widgets/BaseToolTip.cpp \
	src/gui/base/widgets/BaseWidgetChart.cpp \
	src/gui/base/widgets/BaseWidgetControl.cpp \
	src/gui/base/widgets/BaseWidgetCsvSettings.cpp \
	src/gui/base/widgets/BaseWidgetData.cpp \
	src/gui/base/widgets/BaseWidgetDateEdit.cpp \
	src/gui/base/widgets/BaseWidgetDateTimeEdit.cpp \
	src/gui/base/widgets/BaseWidgetDurationEdit.cpp \
	src/gui/base/widgets/BaseWidgetExtra.cpp \
	src/gui/base/widgets/BaseWidgetExtraList.cpp \
	src/gui/base/widgets/BaseWidgetFileEdit.cpp \
	src/gui/base/widgets/BaseWidgetMain.cpp \
	src/gui/base/widgets/BaseWidgetRating.cpp \
	src/gui/base/widgets/BaseWidgetSettings.cpp \
	src/gui/base/widgets/BaseWidgetSummary.cpp \
	src/gui/base/widgets/BaseWidgetTree.cpp \
	src/gui/base/widgets/BaseWidgetTreeItem.cpp \
	src/gui/bike/data/BikeData.cpp \
	src/gui/bike/data/BikeDataConverter.cpp \
	src/gui/bike/data/BikeDataList.cpp \
	src/gui/bike/data/BikeSettings.cpp \
	src/gui/bike/data/BikeTrip.cpp \
	src/gui/bike/data/BikeTripConverter.cpp \
	src/gui/bike/data/BikeTripList.cpp \
	src/gui/bike/widgets/BikeWidgetChart.cpp \
	src/gui/bike/widgets/BikeWidgetControl.cpp \
	src/gui/bike/widgets/BikeWidgetData.cpp \
	src/gui/bike/widgets/BikeWidgetDataList.cpp \
	src/gui/bike/widgets/BikeWidgetMain.cpp \
	src/gui/bike/widgets/BikeWidgetSettings.cpp \
	src/gui/bike/widgets/BikeWidgetSummary.cpp \
	src/gui/bike/widgets/BikeWidgetTrip.cpp \
	src/gui/bike/widgets/BikeWidgetTripList.cpp \
	src/gui/books/data/BooksData.cpp \
	src/gui/books/data/BooksDataConverter.cpp \
	src/gui/books/data/BooksDataList.cpp \
	src/gui/books/data/BooksSettings.cpp \
	src/gui/books/widgets/BooksWidgetChart.cpp \
	src/gui/books/widgets/BooksWidgetControl.cpp \
	src/gui/books/widgets/BooksWidgetData.cpp \
	src/gui/books/widgets/BooksWidgetDataList.cpp \
	src/gui/books/widgets/BooksWidgetMain.cpp \
	src/gui/books/widgets/BooksWidgetSettings.cpp \
	src/gui/books/widgets/BooksWidgetSummary.cpp \
	src/gui/coins/data/CoinsData.cpp \
	src/gui/coins/data/CoinsDataConverter.cpp \
	src/gui/coins/data/CoinsDataList.cpp \
	src/gui/coins/data/CoinsSettings.cpp \
	src/gui/coins/widgets/CoinsWidgetChart.cpp \
	src/gui/coins/widgets/CoinsWidgetControl.cpp \
	src/gui/coins/widgets/CoinsWidgetData.cpp \
	src/gui/coins/widgets/CoinsWidgetDataList.cpp \
	src/gui/coins/widgets/CoinsWidgetMain.cpp \
	src/gui/coins/widgets/CoinsWidgetSettings.cpp \
	src/gui/coins/widgets/CoinsWidgetSummary.cpp \
	src/gui/concerts/data/ConcertsData.cpp \
	src/gui/concerts/data/ConcertsDataConverter.cpp \
	src/gui/concerts/data/ConcertsDataList.cpp \
	src/gui/concerts/data/ConcertsSettings.cpp \
	src/gui/concerts/widgets/ConcertsWidgetChart.cpp \
	src/gui/concerts/widgets/ConcertsWidgetControl.cpp \
	src/gui/concerts/widgets/ConcertsWidgetData.cpp \
	src/gui/concerts/widgets/ConcertsWidgetDataList.cpp \
	src/gui/concerts/widgets/ConcertsWidgetMain.cpp \
	src/gui/concerts/widgets/ConcertsWidgetSettings.cpp \
	src/gui/concerts/widgets/ConcertsWidgetSummary.cpp \
	src/gui/flights/data/FlightsData.cpp \
	src/gui/flights/data/FlightsDataConverter.cpp \
	src/gui/flights/data/FlightsDataList.cpp \
	src/gui/flights/data/FlightsSettings.cpp \
	src/gui/flights/widgets/FlightsWidgetChart.cpp \
	src/gui/flights/widgets/FlightsWidgetControl.cpp \
	src/gui/flights/widgets/FlightsWidgetData.cpp \
	src/gui/flights/widgets/FlightsWidgetDataList.cpp \
	src/gui/flights/widgets/FlightsWidgetMain.cpp \
	src/gui/flights/widgets/FlightsWidgetSettings.cpp \
	src/gui/flights/widgets/FlightsWidgetSummary.cpp \
	src/gui/games/data/GamesData.cpp \
	src/gui/games/data/GamesDataConverter.cpp \
	src/gui/games/data/GamesDataList.cpp \
	src/gui/games/data/GamesSettings.cpp \
	src/gui/games/widgets/GamesWidgetChart.cpp \
	src/gui/games/widgets/GamesWidgetControl.cpp \
	src/gui/games/widgets/GamesWidgetData.cpp \
	src/gui/games/widgets/GamesWidgetDataList.cpp \
	src/gui/games/widgets/GamesWidgetMain.cpp \
	src/gui/games/widgets/GamesWidgetSettings.cpp \
	src/gui/games/widgets/GamesWidgetSummary.cpp \
	src/gui/movies/data/MoviesData.cpp \
	src/gui/movies/data/MoviesDataConverter.cpp \
	src/gui/movies/data/MoviesDataList.cpp \
	src/gui/movies/data/MoviesFavoritesConverter.cpp \
	src/gui/movies/data/MoviesSettings.cpp \
	src/gui/movies/widgets/MoviesWidgetChart.cpp \
	src/gui/movies/widgets/MoviesWidgetControl.cpp \
	src/gui/movies/widgets/MoviesWidgetData.cpp \
	src/gui/movies/widgets/MoviesWidgetDataList.cpp \
	src/gui/movies/widgets/MoviesWidgetMain.cpp \
	src/gui/movies/widgets/MoviesWidgetSettings.cpp \
	src/gui/movies/widgets/MoviesWidgetSummary.cpp \
	src/gui/music/data/MusicData.cpp \
	src/gui/music/data/MusicDataConverter.cpp \
	src/gui/music/data/MusicDataList.cpp \
	src/gui/music/data/MusicSettings.cpp \
	src/gui/music/widgets/MusicWidgetChart.cpp \
	src/gui/music/widgets/MusicWidgetControl.cpp \
	src/gui/music/widgets/MusicWidgetData.cpp \
	src/gui/music/widgets/MusicWidgetDataList.cpp \
	src/gui/music/widgets/MusicWidgetMain.cpp \
	src/gui/music/widgets/MusicWidgetSettings.cpp \
	src/gui/music/widgets/MusicWidgetSummary.cpp \
	src/gui/player/data/PlayerAlbum.cpp \
	src/gui/player/data/PlayerArtist.cpp \
	src/gui/player/data/PlayerLibrary.cpp \
	src/gui/player/data/PlayerSettings.cpp \
	src/gui/player/data/PlayerTrack.cpp \
	src/gui/player/storage/PlayerStorage.cpp \
	src/gui/player/storage/PlayerXmlParser.cpp \
	src/gui/player/widgets/PlayerWidgetChart.cpp \
	src/gui/player/widgets/PlayerWidgetControl.cpp \
	src/gui/player/widgets/PlayerWidgetDataList.cpp \
	src/gui/player/widgets/PlayerWidgetMain.cpp \
	src/gui/player/widgets/PlayerWidgetSettings.cpp \
	src/gui/player/widgets/PlayerWidgetSummary.cpp \
	src/gui/trekking/data/TrekkingData.cpp \
	src/gui/trekking/data/TrekkingDataConverter.cpp \
	src/gui/trekking/data/TrekkingDataList.cpp \
	src/gui/trekking/data/TrekkingSettings.cpp \
	src/gui/trekking/widgets/TrekkingWidgetChart.cpp \
	src/gui/trekking/widgets/TrekkingWidgetControl.cpp \
	src/gui/trekking/widgets/TrekkingWidgetData.cpp \
	src/gui/trekking/widgets/TrekkingWidgetDataList.cpp \
	src/gui/trekking/widgets/TrekkingWidgetMain.cpp \
	src/gui/trekking/widgets/TrekkingWidgetSettings.cpp \
	src/gui/trekking/widgets/TrekkingWidgetSummary.cpp \
	src/gui/trips/data/TripsData.cpp \
	src/gui/trips/data/TripsDataConverter.cpp \
	src/gui/trips/data/TripsDataList.cpp \
	src/gui/trips/data/TripsSettings.cpp \
	src/gui/trips/widgets/TripsFlowPoint.cpp \
	src/gui/trips/widgets/TripsFlowPoints.cpp \
	src/gui/trips/widgets/TripsWidgetChart.cpp \
	src/gui/trips/widgets/TripsWidgetControl.cpp \
	src/gui/trips/widgets/TripsWidgetData.cpp \
	src/gui/trips/widgets/TripsWidgetDataList.cpp \
	src/gui/trips/widgets/TripsWidgetMain.cpp \
	src/gui/trips/widgets/TripsWidgetSettings.cpp \
	src/gui/trips/widgets/TripsWidgetSummary.cpp \
	src/storage/Storage.cpp \
	src/storage/csv/CsvSettings.cpp \
	src/storage/csv/CsvStorage.cpp

HEADERS += \
	src/HobbyTracker.h \
	src/common/Global.h \
	src/common/Helper.h \
	src/common/Regions.h \
	src/gui/MainWindow.h \
	src/gui/base/data/BaseData.h \
	src/gui/base/data/BaseDataList.h \
	src/gui/base/data/BaseExtra.h \
	src/gui/base/data/BaseExtraConverter.h \
	src/gui/base/data/BaseExtraList.h \
	src/gui/base/data/BaseSettings.h \
	src/gui/base/widgets/BaseButtonAdd.h \
	src/gui/base/widgets/BaseButtonCollapse.h \
	src/gui/base/widgets/BaseButtonExpand.h \
	src/gui/base/widgets/BaseButtonSave.h \
	src/gui/base/widgets/BaseButtonSettings.h \
	src/gui/base/widgets/BaseButtonShow.h \
	src/gui/base/widgets/BaseComboBox.h \
	src/gui/base/widgets/BaseComboEdit.h \
	src/gui/base/widgets/BaseEditSearch.h \
	src/gui/base/widgets/BaseFlowContainer.h \
	src/gui/base/widgets/BaseFlowItem.h \
	src/gui/base/widgets/BaseFlowLayout.h \
	src/gui/base/widgets/BaseFlowMimeData.h \
	src/gui/base/widgets/BaseFlowPlaceholder.h \
	src/gui/base/widgets/BaseFlowWithComboEdit.h \
	src/gui/base/widgets/BaseFlowWithLineEdit.h \
	src/gui/base/widgets/BaseToolTip.h \
	src/gui/base/widgets/BaseWidgetChart.h \
	src/gui/base/widgets/BaseWidgetControl.h \
	src/gui/base/widgets/BaseWidgetCsvSettings.h \
	src/gui/base/widgets/BaseWidgetData.h \
	src/gui/base/widgets/BaseWidgetDateEdit.h \
	src/gui/base/widgets/BaseWidgetDateTimeEdit.h \
	src/gui/base/widgets/BaseWidgetDurationEdit.h \
	src/gui/base/widgets/BaseWidgetExtra.h \
	src/gui/base/widgets/BaseWidgetExtraList.h \
	src/gui/base/widgets/BaseWidgetFileEdit.h \
	src/gui/base/widgets/BaseWidgetMain.h \
	src/gui/base/widgets/BaseWidgetRating.h \
	src/gui/base/widgets/BaseWidgetSettings.h \
	src/gui/base/widgets/BaseWidgetSummary.h \
	src/gui/base/widgets/BaseWidgetTree.h \
	src/gui/base/widgets/BaseWidgetTreeItem.h \
	src/gui/bike/common/BikeCommon.h \
	src/gui/bike/data/BikeData.h \
	src/gui/bike/data/BikeDataConverter.h \
	src/gui/bike/data/BikeDataList.h \
	src/gui/bike/data/BikeSettings.h \
	src/gui/bike/data/BikeTrip.h \
	src/gui/bike/data/BikeTripConverter.h \
	src/gui/bike/data/BikeTripList.h \
	src/gui/bike/widgets/BikeWidgetChart.h \
	src/gui/bike/widgets/BikeWidgetControl.h \
	src/gui/bike/widgets/BikeWidgetData.h \
	src/gui/bike/widgets/BikeWidgetDataList.h \
	src/gui/bike/widgets/BikeWidgetMain.h \
	src/gui/bike/widgets/BikeWidgetSettings.h \
	src/gui/bike/widgets/BikeWidgetSummary.h \
	src/gui/bike/widgets/BikeWidgetTrip.h \
	src/gui/bike/widgets/BikeWidgetTripList.h \
	src/gui/books/common/BooksCommon.h \
	src/gui/books/data/BooksData.h \
	src/gui/books/data/BooksDataConverter.h \
	src/gui/books/data/BooksDataList.h \
	src/gui/books/data/BooksSettings.h \
	src/gui/books/widgets/BooksWidgetChart.h \
	src/gui/books/widgets/BooksWidgetControl.h \
	src/gui/books/widgets/BooksWidgetData.h \
	src/gui/books/widgets/BooksWidgetDataList.h \
	src/gui/books/widgets/BooksWidgetMain.h \
	src/gui/books/widgets/BooksWidgetSettings.h \
	src/gui/books/widgets/BooksWidgetSummary.h \
	src/gui/coins/common/CoinsCommon.h \
	src/gui/coins/data/CoinsData.h \
	src/gui/coins/data/CoinsDataConverter.h \
	src/gui/coins/data/CoinsDataList.h \
	src/gui/coins/data/CoinsSettings.h \
	src/gui/coins/widgets/CoinsWidgetChart.h \
	src/gui/coins/widgets/CoinsWidgetControl.h \
	src/gui/coins/widgets/CoinsWidgetData.h \
	src/gui/coins/widgets/CoinsWidgetDataList.h \
	src/gui/coins/widgets/CoinsWidgetMain.h \
	src/gui/coins/widgets/CoinsWidgetSettings.h \
	src/gui/coins/widgets/CoinsWidgetSummary.h \
	src/gui/concerts/common/ConcertsCommon.h \
	src/gui/concerts/data/ConcertsData.h \
	src/gui/concerts/data/ConcertsDataConverter.h \
	src/gui/concerts/data/ConcertsDataList.h \
	src/gui/concerts/data/ConcertsSettings.h \
	src/gui/concerts/widgets/ConcertsWidgetChart.h \
	src/gui/concerts/widgets/ConcertsWidgetControl.h \
	src/gui/concerts/widgets/ConcertsWidgetData.h \
	src/gui/concerts/widgets/ConcertsWidgetDataList.h \
	src/gui/concerts/widgets/ConcertsWidgetMain.h \
	src/gui/concerts/widgets/ConcertsWidgetSettings.h \
	src/gui/concerts/widgets/ConcertsWidgetSummary.h \
	src/gui/flights/common/FlightsCommon.h \
	src/gui/flights/data/FlightsData.h \
	src/gui/flights/data/FlightsDataConverter.h \
	src/gui/flights/data/FlightsDataList.h \
	src/gui/flights/data/FlightsSettings.h \
	src/gui/flights/widgets/FlightsWidgetChart.h \
	src/gui/flights/widgets/FlightsWidgetControl.h \
	src/gui/flights/widgets/FlightsWidgetData.h \
	src/gui/flights/widgets/FlightsWidgetDataList.h \
	src/gui/flights/widgets/FlightsWidgetMain.h \
	src/gui/flights/widgets/FlightsWidgetSettings.h \
	src/gui/flights/widgets/FlightsWidgetSummary.h \
	src/gui/games/common/GamesCommon.h \
	src/gui/games/data/GamesData.h \
	src/gui/games/data/GamesDataConverter.h \
	src/gui/games/data/GamesDataList.h \
	src/gui/games/data/GamesSettings.h \
	src/gui/games/widgets/GamesWidgetChart.h \
	src/gui/games/widgets/GamesWidgetControl.h \
	src/gui/games/widgets/GamesWidgetData.h \
	src/gui/games/widgets/GamesWidgetDataList.h \
	src/gui/games/widgets/GamesWidgetMain.h \
	src/gui/games/widgets/GamesWidgetSettings.h \
	src/gui/games/widgets/GamesWidgetSummary.h \
	src/gui/movies/common/MoviesCommon.h \
	src/gui/movies/data/MoviesData.h \
	src/gui/movies/data/MoviesDataConverter.h \
	src/gui/movies/data/MoviesDataList.h \
	src/gui/movies/data/MoviesFavoritesConverter.h \
	src/gui/movies/data/MoviesSettings.h \
	src/gui/movies/widgets/MoviesWidgetChart.h \
	src/gui/movies/widgets/MoviesWidgetControl.h \
	src/gui/movies/widgets/MoviesWidgetData.h \
	src/gui/movies/widgets/MoviesWidgetDataList.h \
	src/gui/movies/widgets/MoviesWidgetMain.h \
	src/gui/movies/widgets/MoviesWidgetSettings.h \
	src/gui/movies/widgets/MoviesWidgetSummary.h \
	src/gui/music/common/MusicCommon.h \
	src/gui/music/data/MusicData.h \
	src/gui/music/data/MusicDataConverter.h \
	src/gui/music/data/MusicDataList.h \
	src/gui/music/data/MusicSettings.h \
	src/gui/music/widgets/MusicWidgetChart.h \
	src/gui/music/widgets/MusicWidgetControl.h \
	src/gui/music/widgets/MusicWidgetData.h \
	src/gui/music/widgets/MusicWidgetDataList.h \
	src/gui/music/widgets/MusicWidgetMain.h \
	src/gui/music/widgets/MusicWidgetSettings.h \
	src/gui/music/widgets/MusicWidgetSummary.h \
	src/gui/player/common/PlayerCommon.h \
	src/gui/player/data/PlayerAlbum.h \
	src/gui/player/data/PlayerArtist.h \
	src/gui/player/data/PlayerLibrary.h \
	src/gui/player/data/PlayerSettings.h \
	src/gui/player/data/PlayerTrack.h \
	src/gui/player/storage/PlayerStorage.h \
	src/gui/player/storage/PlayerXmlParser.h \
	src/gui/player/widgets/PlayerWidgetChart.h \
	src/gui/player/widgets/PlayerWidgetControl.h \
	src/gui/player/widgets/PlayerWidgetDataList.h \
	src/gui/player/widgets/PlayerWidgetMain.h \
	src/gui/player/widgets/PlayerWidgetSettings.h \
	src/gui/player/widgets/PlayerWidgetSummary.h \
	src/gui/trekking/common/TrekkingCommon.h \
	src/gui/trekking/data/TrekkingData.h \
	src/gui/trekking/data/TrekkingDataConverter.h \
	src/gui/trekking/data/TrekkingDataList.h \
	src/gui/trekking/data/TrekkingSettings.h \
	src/gui/trekking/widgets/TrekkingWidgetChart.h \
	src/gui/trekking/widgets/TrekkingWidgetControl.h \
	src/gui/trekking/widgets/TrekkingWidgetData.h \
	src/gui/trekking/widgets/TrekkingWidgetDataList.h \
	src/gui/trekking/widgets/TrekkingWidgetMain.h \
	src/gui/trekking/widgets/TrekkingWidgetSettings.h \
	src/gui/trekking/widgets/TrekkingWidgetSummary.h \
	src/gui/trips/common/TripsCommon.h \
	src/gui/trips/data/TripsData.h \
	src/gui/trips/data/TripsDataConverter.h \
	src/gui/trips/data/TripsDataList.h \
	src/gui/trips/data/TripsSettings.h \
	src/gui/trips/widgets/TripsFlowPoint.h \
	src/gui/trips/widgets/TripsFlowPoints.h \
	src/gui/trips/widgets/TripsWidgetChart.h \
	src/gui/trips/widgets/TripsWidgetControl.h \
	src/gui/trips/widgets/TripsWidgetData.h \
	src/gui/trips/widgets/TripsWidgetDataList.h \
	src/gui/trips/widgets/TripsWidgetMain.h \
	src/gui/trips/widgets/TripsWidgetSettings.h \
	src/gui/trips/widgets/TripsWidgetSummary.h \
	src/storage/Storage.h \
	src/storage/csv/CsvData.h \
	src/storage/csv/CsvSettings.h \
	src/storage/csv/CsvStorage.h

RESOURCES += \
	res/HobbyTracker.qrc
