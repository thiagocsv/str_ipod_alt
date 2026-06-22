#pragma once

#include <string>
#include <cstdio>
#include <cstdint>

struct __attribute__((packed)) ArtistFilter
{
    char name[34];
    uint32_t first_album;
    uint32_t total;
};

struct __attribute__((packed)) AlbumFilter
{
    char name[34];
    uint32_t first_track;
    uint32_t total;
};

struct __attribute__((packed)) TrackFilter
{
    char name[40];
    uint32_t folder;
    char file[3];
};

struct __attribute__((packed)) GenreFilter
{
    char name[14];
};

class Searcher
{
public:
    static bool getArtist(uint32_t loc, ArtistFilter& out);
    static bool getAlbum(uint32_t loc, AlbumFilter& out);
    static bool getTrack(uint32_t loc, TrackFilter& out);
    static uint32_t getTotal(const std::string& type); // Adicionado - debug
    static std::string filePath(const TrackFilter& track);
};
