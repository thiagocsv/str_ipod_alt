#include "include/Searcher.hpp"
#include <cstdio> // Adicionado cstdio - debug

bool Searcher::getArtist(uint32_t pos, ArtistFilter& out) // uint32_t - debug
{
    std::FILE* file = std::fopen("/sdcard/data/artists.bin", "rb");
    if(!file)
        return false;

    std::fseek(file, pos * sizeof(ArtistFilter), SEEK_SET); // Removido 4* - debug
    bool found = (std::fread(&out, sizeof(ArtistFilter), 1, file) == 1);

    std::fclose(file);
    return found;
}

bool Searcher::getAlbum(uint32_t pos, AlbumFilter& out) // uint32_t - debug
{
    std::FILE* file = std::fopen("/sdcard/data/albums.bin", "rb");
    if(!file)
        return false;

    std::fseek(file, pos * sizeof(AlbumFilter), SEEK_SET); // Removido 4* - debug
    bool found = (std::fread(&out, sizeof(AlbumFilter), 1, file) == 1);

    std::fclose(file);
    return found;
}

bool Searcher::getTrack(uint32_t pos, TrackFilter& out) // uint32_t - debug
{
    std::FILE* file = std::fopen("/sdcard/songs.bin", "rb");
    if(!file)
        return false;

    std::fseek(file, pos * sizeof(TrackFilter), SEEK_SET); // Removido 4* - debug
    bool found = (std::fread(&out, sizeof(TrackFilter), 1, file) == 1);

    std::fclose(file);
    return found;
}

uint32_t Searcher::getTotal(const std::string& type) // Implementado - debug
{
    std::string path;
    size_t itemSize = 0;
    if(type == "artists") { path = "/sdcard/data/artists.bin"; itemSize = sizeof(ArtistFilter); }
    else if(type == "albums") { path = "/sdcard/data/albums.bin"; itemSize = sizeof(AlbumFilter); }
    else if(type == "tracks") { path = "/sdcard/songs.bin"; itemSize = sizeof(TrackFilter); }
    else return 0;

    std::FILE* f = std::fopen(path.c_str(), "rb");
    if(!f) return 0;
    std::fseek(f, 0, SEEK_END);
    long size = std::ftell(f);
    std::fclose(f);
    return (itemSize > 0) ? (size / itemSize) : 0;
}

std::string Searcher::filePath(const TrackFilter& song)
{
    char filepath[64];
    std::snprintf(filepath, sizeof(filepath), "/sdcard/music/F%02lu/%s.mp3", (unsigned long)song.folder, song.file); // Cast para lu - debug
    return std::string(filepath);
}
