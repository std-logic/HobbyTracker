#include "PlayerLibrary.h"
#include "../common/PlayerCommon.h"

#include <unordered_set>

uint32_t Player::Library::playCount() const
{
	uint32_t sum = 0;
	for (const auto& item : _artists) { sum += item.second.playCount(); }
	return sum;
}

uint64_t Player::Library::size() const
{
	auto sum = uint64_t(0);
	for (const auto& item : _artists) { sum += item.second.size(); }
	return sum;
}

uint64_t Player::Library::time() const
{
	auto sum = uint64_t(0);
	for (const auto& item : _artists) { sum += item.second.time(); }
	return sum;
}

size_t Player::Library::artistsCount(bool expand_misc) const
{
	size_t sum = _artists.size();
	if (expand_misc) {
		for (const auto& [artist_title, artist] : _artists) {
			if (artist_title == artist_title_misc) {
				sum += artist.albumsCount() - 1;
				break;
			}
		}
	}
	return sum;
}

size_t Player::Library::albumsCount() const
{
	size_t sum = 0;
	for (const auto& item : _artists) { sum += item.second.albumsCount(); }
	return sum;
}

size_t Player::Library::tracksCount() const
{
	size_t sum = 0;
	for (const auto& item : _artists) { sum += item.second.tracksCount(); }
	return sum;
}

std::vector<Player::Library::TopArtistsData> Player::Library::topArtists(int top_size) const
{
	std::vector<TopArtistsData> artists_list;
	for (const auto& [artist_title, artist] : _artists) {
		artists_list.emplace_back(TopArtistsData{&artist, artist.playCount()});
	}
	std::sort(artists_list.begin(), artists_list.end(),
			  [](const TopArtistsData& a, const TopArtistsData& b)
			  {return (a.second > b.second);});
	return std::vector<TopArtistsData>{artists_list.begin(), artists_list.begin()+top_size};
}

std::vector<Player::Library::TopAlbumsData> Player::Library::topAlbums(int top_size) const
{
	std::vector<TopAlbumsData> albums_list;
	for (const auto& [artist_title, artist] : _artists) {
		for (const auto& [album_title, album] : artist) {
			albums_list.emplace_back(TopAlbumsData{&album, album.playCount()});
		}
	}
	std::sort(albums_list.begin(), albums_list.end(),
			  [](const TopAlbumsData& a, const TopAlbumsData& b)
			  {return (a.second > b.second);});
	return std::vector<TopAlbumsData>{albums_list.begin(), albums_list.begin()+top_size};
}

std::vector<Player::Library::TopTracksData> Player::Library::topTracks(int top_size) const
{
	std::vector<TopTracksData> tracks_list;
	for (const auto& [artist_title, artist] : _artists) {
		for (const auto& [album_title, album] : artist) {
			for (const auto& track : album) {
				tracks_list.emplace_back(TopTracksData{&track, track.playCount()});
			}
		}
	}
	std::sort(tracks_list.begin(), tracks_list.end(),
			  [](const TopTracksData& a, const TopTracksData& b)
			  {return (a.second > b.second);});
	return std::vector<TopTracksData>{tracks_list.begin(), tracks_list.begin()+top_size};
}

std::tuple<int, int, int> Player::Library::playedCount() const
{
	int played_artists = 0, played_albums = 0, played_tracks = 0;
	for (const auto& [artist_title, artist] : _artists) {
		bool played_artist_found = false;
		for (const auto& [album_title, album] : artist) {
			bool played_album_found = false;
			for (const auto& track : album) {
				if (track.playCount()) {
					if (!played_artist_found) {
						played_artist_found = true;
						++played_artists;
					}
					if (!played_album_found) {
						played_album_found = true;
						++played_albums;
					}
					++played_tracks;
				}
			}
		}
	}
	return std::make_tuple(played_artists, played_albums, played_tracks);
}

Player::Library::GenresData Player::Library::genres() const
{
	GenresData genres;
	for (const auto& [artist_title, artist] : _artists) {
		for (const auto& [album_title, album] : artist) {
			for (const auto& track : album) {
				auto& item_genre = genres[track.genre()];
				if (item_genre.isTitleEmpty()) { item_genre.setTitle(_title); }
				auto& item_artist = item_genre[track.artist()];
				if (item_artist.isTitleEmpty()) { item_artist.setTitle(track.artist()); }
				auto& item_album = item_artist[track.album()];
				if (item_album.isTitleEmpty()) { item_album.setTitle(track.album()); }
				item_album.addTrack(track);
			}
		}
	}
	return genres;
}

Player::Library::FormatsData Player::Library::formats() const
{
	FormatsData formats;
	for (const auto& [artist_title, artist] : _artists) {
		for (const auto& [album_title, album] : artist) {
			for (const auto& track : album) {
				auto& item_format = formats[track.format()];
				if (item_format.isTitleEmpty()) { item_format.setTitle(_title); }
				auto& item_artist = item_format[track.artist()];
				if (item_artist.isTitleEmpty()) { item_artist.setTitle(track.artist()); }
				auto& item_album = item_artist[track.album()];
				if (item_album.isTitleEmpty()) { item_album.setTitle(track.album()); }
				item_album.addTrack(track);
			}
		}
	}
	return formats;
}

Player::Library::YearsData Player::Library::years() const
{
	YearsData years;
	for (const auto& [artist_title, artist] : _artists) {
		for (const auto& [album_title, album] : artist) {
			for (const auto& track : album) {
				auto& item_year = years[Helper::epochString(track.year(), 1)];
				if (item_year.isTitleEmpty()) { item_year.setTitle(_title); }
				auto& item_artist = item_year[track.artist()];
				if (item_artist.isTitleEmpty()) { item_artist.setTitle(track.artist()); }
				auto& item_album = item_artist[track.album()];
				if (item_album.isTitleEmpty()) { item_album.setTitle(track.album()); }
				item_album.addTrack(track);
			}
		}
	}
	return years;
}

Player::Library::Summary Player::Library::summary(bool expand_misc) const
{
	Summary sum;
	std::unordered_set<QString> list_of_genres;
	for (const auto& [artist_title, artist] : _artists) {
		for (const auto& [album_title, album] : artist) {
			for (const auto& track : album) {
				list_of_genres.insert(track.genre());
				Helper::checkMinMax(track.year(), &sum.min_year, &sum.max_year);
			}
		}
	}
	sum.title = titleOnlyDate();
	sum.artists_num = artistsCount(expand_misc);
	sum.albums_num = albumsCount();
	sum.tracks_num = tracksCount();
	sum.play_count = playCount();
	sum.genres_num = list_of_genres.size();
	return sum;
}

QString Player::Library::summaryString(bool expand_misc) const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Файл"), _title);
	text += Helper::htmlTableRow(tr("Год"), yearString());
	text += Helper::htmlTableRow(tr("Групп"), QString::number(artistsCount(expand_misc)));
	text += Helper::htmlTableRow(tr("Альбомов"), QString::number(albumsCount()));
	text += Helper::htmlTableRow(tr("Треков"), QString::number(tracksCount()));
	text += Helper::htmlTableRow(tr("Прослушиваний"), QString::number(playCount()));
	text += Helper::htmlTableRow(tr("Длина"), Helper::timeString(time()));
	text += Helper::htmlTableRow(tr("Размер"), Helper::sizeString(size()));
	text += Helper::htmlTableEnd();
	return text;
}
