#include <SFML/Audio.hpp>
#include<iostream>
#include<conio.h>
#include <algorithm>
#include <cctype>
#include <limits>
#include "CircularDoublyLinkedList.h"

using namespace std;
using namespace sf;

string toLower(string s)
{
	transform(s.begin(), s.end(), s.begin(), ::tolower);
	return s;
}

struct Track
{
private:
	static int tracks;
	void getDuration()
	{
		Music music;
		if (!music.openFromFile(path))
		{
			cout << "\nFailed to open file\n";
		}
		else
		{
			sf::Time dur = music.getDuration();
			duration = (int)dur.asSeconds();
		}
	}
public:
	const int id;
	string title;
	string artist;
	int duration;
	string path;

	Track(string p = "assets/audio/abtabi.mp3", string t="Tab Tabi",string a = "me") :id(++tracks), path(p),title(t) ,artist(a),duration(0)
	{
		getDuration();
	}

	
	void getInfo()
	{
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << "\nEnter Title: ";
		getline(cin, title);

		cout << "\nEnter Artist Name: ";
		getline(cin, artist);

		cout << "\nEnter Path of Track:";
		getline(cin, path);

		getDuration();
		cout << endl;
	}

	friend ostream& operator<<(ostream &c,const Track &obj)
	{
		c<<"ID: "<<obj.id<<endl
			<<"Title: "<<obj.title<<endl
			<<"Artist: "<<obj.artist<<endl
			<<"Duration :"<< (obj.duration / 60) << ":" << (obj.duration % 60);
		return c;
	}


};
int Track::tracks = 0;

class MusicPlayer
{
private:
	CDLL <Track>list;
	dnode<Track>* current;

	sf::Music player;
	bool loaded = false;

public:
	MusicPlayer()
	{
		current = NULL;
	}

	MusicPlayer(const MusicPlayer& obj)
	{
		list = obj.list;
		current = list.getHeadAddr();
	}

	~MusicPlayer()
	{
		current = nullptr;
	}

	void play()
	{
		while (true) 
		{
			if (current == NULL) { cout << "Playlist is empty.\n"; return; }

			if (!player.openFromFile(current->d.path))
			{
				cout << "Failed to open: " << current->d.path << "\n";
				loaded = false;
				return;
			}

			loaded = true;
			player.play();
			cout << "\nNow Playing:\n" << current->d << "\n";

			char choice;
			bool quit = false;
			while (true)
			{
				cout << "\np=play/pause | s=stop | n=next | b=back | q=quit\n";
				cout << "Your Choice: ";
				choice = _getche();

				if (choice == 'p') 
				{
					if (player.getStatus() == sf::SoundSource::Status::Playing) { player.pause(); cout << "\nPaused"; }
					else { player.play(); cout << "\nContinued"; }
				}
				else if (choice == 's') { player.stop(); cout << "\nStopped Playing"; loaded = false; }
				else if (choice == 'n') { player.stop(); cout << "\nMoved Next"; current = current->next; break; }
				else if (choice == 'b') { player.stop(); cout << "\nMoved Previous"; current = current->prev; break; }
				else if (choice == 'q') { player.stop(); loaded = false; quit = true; break; }
				else cout << "Invalid choice.\n";
			}
			if (quit) return;  //exit outer loop only on 'q'
			//otherwise outer loop continues with new current
		}
	}

	void addTrackBegin()
	{
		Track obj;
		obj.getInfo();
		list.insertAtStart(obj);
		current = list.getHeadAddr();
	}

	void addTrackEnd()
	{
		Track obj;
		obj.getInfo();
		list.insertAtEnd(obj);
		current = list.getHeadAddr();
	}

	void addTrackAnyPos()
	{
		Track obj;
		obj.getInfo();
		int n;
		cout << "Enter Position to Add Track: ";
		cin >> n;
		list.insertAtAnyposition(n,obj);
		current = list.getHeadAddr();
	}

	void delTrack()
	{
		if (list.isEmpty())
		{
			cout << "Playlist is empty.\n";
			return;
		}

		int targetId;
		cout << "\nEnter Track ID to Delete: ";
		cin >> targetId;

		dnode<Track>* head = list.getHeadAddr();
		dnode<Track>* temp = head;

		int index = 1;
		bool found = false;

		do
		{
			if (temp->d.id == targetId)
			{
				found = true;
				break;
			}
			temp = temp->next;
			index++;
		} while (temp != head);

		if (!found)
		{
			cout << "Track ID not found.\n";
			return;
		}

		//if current points to the deleted node, move it safely
		if (current == temp)
		{
			//stop current audio before deleting
			if (loaded) player.stop();
			loaded = false;
			current = temp->next;
		}

		list.deleteAtAnyposition(index);

		if (list.isEmpty())
			current = NULL;

		cout << "Track deleted successfully.\n";
	}

	void searchTrack()
	{
		if (list.isEmpty())
		{
			cout << "Playlist is empty.\n";
			return;
		}

		string target;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "\nEnter Track Title to Search: ";
		getline(cin, target);

		dnode<Track>* head = list.getHeadAddr();
		dnode<Track>* temp = head;

		int index = 1;
		bool found = false;

		do
		{
			if (toLower(temp->d.title) == toLower(target))
			{
				found = true;
				break;
			}
			temp = temp->next;
			index++;
		} while (temp != head);

		if (!found)
		{
			cout << "Track Title not found.\n";
			return;
		}

		Track obj = list.searchAtPos(index);
		cout << "\nTrack Found:\n" << obj << endl;

	}

	void display()
	{
		cout << "\nEntire Playlist is: \n\n";
		list.displayForward();
	}

	void moveNext()
	{
		if (current == NULL)
		{
			cout << "No Track exists" << endl;
			return;
		}
		
		else
		{
			cout << "Moved Next one Track: ";
			current = current->next;
		}

		cout << current->d << endl << endl;
	}

	void movePrevious()
	{
		if (current == NULL)
		{
			cout << "No Track exists" << endl;
			return;
		}
		
		else
		{
			cout << "Moved Previous one Track: ";
			current = current->prev;
		}

		cout << current->d << endl << endl;
	}

	void countTracks()
	{
		cout << "\nTotal No. of Tracks in entire Playlist: ";
		cout << list.countNodes();
	}

};

int main()
{
	MusicPlayer p;
	int choice;

	while (true)
	{
		cout << "\n===== Harry RetroPlayer Menu =====\n";
		cout << "1) Add track (begin)\n";
		cout << "2) Add track (end)\n";
		cout << "3) Add track (position)\n";
		cout << "4) Delete track (by ID)\n";
		cout << "5) Search track (by title)\n";
		cout << "6) Display playlist\n";
		cout << "7) Count tracks\n";
		cout << "8) Play Track\n";
		cout << "0) Exit\n";
		cout << "Choose: ";

		cin >> choice;

		if (choice == 0) break;
		else if (choice == 1) p.addTrackBegin();
		else if (choice == 2) p.addTrackEnd();
		else if (choice == 3) p.addTrackAnyPos();
		else if (choice == 4) p.delTrack();
		else if (choice == 5) p.searchTrack();
		else if (choice == 6) p.display();
		else if (choice == 7) p.countTracks();
		else if (choice == 8) p.play();
		else cout << "Invalid choice.\n";
	}
}
