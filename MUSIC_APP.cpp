#include <iostream>
#include <string>
using namespace std;

struct song
{
    string title;
    double duration;
};

class cls_music_track
{
private:
    song* _playlist;
    int _playlist_size;

public:
    static int playlists_counter;
    static song longest_song;

    cls_music_track()
    {
        _playlist = nullptr;
        _playlist_size = 0;
        playlists_counter++;
    }

    ~cls_music_track()
    {
        delete[] _playlist;
        playlists_counter--;
    }

    cls_music_track(const cls_music_track& other)
    {
        _playlist_size = other._playlist_size;
        _playlist = new song[_playlist_size];
        for (int i = 0; i < _playlist_size; i++)
            _playlist[i] = other._playlist[i];
        playlists_counter++;
    }

    void add_new_song()
    {
        int n;
        cin >> n;

        song* temp = new song[_playlist_size + n];

        for (int i = 0; i < _playlist_size; i++)
            temp[i] = _playlist[i];

        for (int i = _playlist_size; i < _playlist_size + n; i++)
        {
            cin >> temp[i].title >> temp[i].duration;
            if (temp[i].duration > longest_song.duration)
                longest_song = temp[i];
        }

        delete[] _playlist;
        _playlist = temp;
        _playlist_size += n;
    }

    static int get_total_playlists()
    {
        return playlists_counter;
    }

    static void show_longest_song()
    {
        cout << longest_song.title << " " << longest_song.duration << endl;
    }

    friend bool operator>=(const cls_music_track& a, const cls_music_track& b)
    {
        return a._playlist_size >= b._playlist_size;
    }

    void operator[](int index) const
    {
        if (index >= 0 && index < _playlist_size)
            cout << _playlist[index].title << endl;
    }

    cls_music_track operator+(const cls_music_track& m) const
    {
        cls_music_track r;

        for (int i = 0; i < _playlist_size; i++)
        {
            for (int j = 0; j < m._playlist_size; j++)
            {
                if (_playlist[i].title == m._playlist[j].title)
                {
                    song* temp = new song[r._playlist_size + 1];
                    for (int k = 0; k < r._playlist_size; k++)
                        temp[k] = r._playlist[k];

                    temp[r._playlist_size] = _playlist[i];

                    delete[] r._playlist;
                    r._playlist = temp;
                    r._playlist_size++;
                }
            }
        }
        return r;
    }

    cls_music_track operator-(const cls_music_track& m) const
    {
        cls_music_track r;
        bool found;

        for (int i = 0; i < _playlist_size; i++)
        {
            found = false;

            for (int j = 0; j < m._playlist_size; j++)
            {
                if (_playlist[i].title == m._playlist[j].title)
                {
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                song* temp = new song[r._playlist_size + 1];
                for (int k = 0; k < r._playlist_size; k++)
                    temp[k] = r._playlist[k];

                temp[r._playlist_size] = _playlist[i];

                delete[] r._playlist;
                r._playlist = temp;
                r._playlist_size++;
            }
        }

        return r;
    }

    void operator--(int)
    {
        if (_playlist_size > 0)
            _playlist_size--;
    }

    void print_songs() const
    {
        for (int i = 0; i < _playlist_size; i++)
            cout << _playlist[i].title << endl;
    }

    void clear_songs()
    {
        delete[] _playlist;
        _playlist = nullptr;
        _playlist_size = 0;
    }
};

int cls_music_track::playlists_counter = 0;
song cls_music_track::longest_song = { "", 0.0 };

int main()
{
    cls_music_track* all_playlists[100] = { nullptr };
    int active_playlist_count = 0;
    int choice = 0;
    int p_index, p_index2, song_index;

    while (choice != 13)
    {
        cout << "\n1.Create\n2.Add\n3.Clear\n4.Copy\n5.Count\n6.Longest\n7.Compare\n8.Play\n9.Common\n10.Unique\n11.Pop\n12.Print\n13.Exit\n";
        cin >> choice;

        switch (choice)
        {
        case 1:
            if (active_playlist_count < 100)
            {
                all_playlists[active_playlist_count] = new cls_music_track();
                active_playlist_count++;
            }
            break;

        case 2:
            cin >> p_index;
            if (p_index >= 0 && p_index < active_playlist_count)
                all_playlists[p_index]->add_new_song();
            break;

        case 3:
            cin >> p_index;
            if (p_index >= 0 && p_index < active_playlist_count)
                all_playlists[p_index]->clear_songs();
            break;

        case 4:
            cin >> p_index >> p_index2;
            if (p_index >= 0 && p_index < active_playlist_count &&
                p_index2 >= 0 && p_index2 < active_playlist_count)
            {
                delete all_playlists[p_index2];
                all_playlists[p_index2] = new cls_music_track(*all_playlists[p_index]);
            }
            break;

        case 5:
            cout << cls_music_track::get_total_playlists() << endl;
            break;

        case 6:
            cls_music_track::show_longest_song();
            break;

        case 7:
            cin >> p_index >> p_index2;
            if (*all_playlists[p_index] >= *all_playlists[p_index2])
                cout << "1\n";
            else
                cout << "0\n";
            break;

        case 8:
            cin >> p_index >> song_index;
            (*all_playlists[p_index])[song_index - 1];
            break;

        case 9:
            cin >> p_index >> p_index2;
            if (active_playlist_count < 100)
            {
                all_playlists[active_playlist_count] =
                    new cls_music_track((*all_playlists[p_index] + *all_playlists[p_index2]));
                all_playlists[active_playlist_count]->print_songs();
                active_playlist_count++;
            }
            break;

        case 10:
            cin >> p_index >> p_index2;
            if (active_playlist_count < 100)
            {
                all_playlists[active_playlist_count] =
                    new cls_music_track((*all_playlists[p_index] - *all_playlists[p_index2]));
                all_playlists[active_playlist_count]->print_songs();
                active_playlist_count++;
            }
            break;

        case 11:
            cin >> p_index;
            (*all_playlists[p_index])--;
            break;

        case 12:
            cin >> p_index;
            all_playlists[p_index]->print_songs();
            break;
        }
    }

    return 0;
}