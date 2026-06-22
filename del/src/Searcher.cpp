#include "include/Searcher.hpp"

bool Searcher::getArtist(uint16_t pos, ArtistFilter& out)
{
    std::FILE* file = std::fopen("/sdcard/data/artists.bin", "rb");
    if(!file)
        return false;

    uint16_t index = 4 * (pos * sizeof(ArtistFilter));

    std::fseek(file, index, SEEK_SET);
    bool found = (std::fread(&out, sizeof(ArtistFilter), 1, file) == 1);

    std::fclose(file);
    return found;
}

bool Searcher::getAlbum(uint16_t pos, AlbumFilter& out)
{
    std::FILE* file = std::fopen("/sdcard/data/albums.bin", "rb");
    if(!file)
        return false;

    uint16_t index = 4 * (pos * sizeof(AlbumFilter));

    std::fseek(file, index, SEEK_SET);
    bool found = (std::fread(&out, sizeof(AlbumFilter), 1, file) == 1);

    std::fclose(file);
    return found;
}

bool Searcher::getTrack(uint16_t pos, TrackFilter& out)
{
    std::FILE* file = std::fopen("/sdcard/songs.bin", "rb");
    if(!file)
        return false;

    uint16_t index = 4 * (pos * sizeof(TrackFilter));

    std::fseek(file, index, SEEK_SET);
    bool found = (std::fread(&out, sizeof(TrackFilter), 1, file) == 1);

    std::fclose(file);
    return found;
}

std::string Searcher::filePath(const TrackFilter& song)
{
    char filepath[64];

    std::snprintf(filepath, sizeof(filepath), "/sdcard/music/F%02d/%s.mp3", song.folder, song.file);

    return std::string(filepath);
}
