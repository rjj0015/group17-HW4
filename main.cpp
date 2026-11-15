#include <iostream>
#include "bowling_frame.h"
#include <random>
#include <vector>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame;
	int game_total = 0;
	int temp_total = 0;
	while(temp)
	{
		game_total += temp->frame_score();
		temp = temp->next_frame();
	}
	return game_total;	
}

int main(int arhc, char *argv[])
{
	int numPlayers;
	//Catches invalid input 
	try{
		if (arhc == 1){
			throw 1;
			if(argv[1] == nullptr){
				throw -1;
			}
		}
	}
	catch(int e){
		cout<< "Must pass in an argument" << e;
	}
	
	numPlayers= stoi(argv[1]);

	
	// Creates a dynamic array of numPlayers pointers, all initialized to nullptr
	std::vector<Bowling_Frame*> playerFramePointers(numPlayers, nullptr);
	
	//Initializes each player pointer to new and unique frame 1
	for(int i = 0; i < numPlayers; i++) {
		playerFramePointers[i] = new Bowling_Frame(1);
	}

	//main loop to create and link player frames
	int counter = 0;
	while(counter < numPlayers) {
		Bowling_Frame* pFrame = playerFramePointers[counter];
		
		for(int i = 2; i <= 10; i++) {
			Bowling_Frame* nFrame = new Bowling_Frame(i);
			nFrame->prev_frame(pFrame);
			pFrame->next_frame(nFrame);
			pFrame = nFrame;
		}
		counter++;
	}

	for(int i = 0; i<numPlayers; i++) {
		// Calls update_scores() enough times to complete all 10 frames (maximum of 21 rolls)
		for (int roll = 0; roll < 21; roll++) {
			playerFramePointers[i]->update_scores();
		}
	
		//iterate through linked list and print values
		Bowling_Frame * traverse = playerFramePointers[i];
	
		while(traverse)
		{
			cout << "Frame " << traverse->frame_num() << ": " << endl
		 		 << " Score 1: " << traverse->score1() << endl
		 	 	<< " Score 2: " << traverse->score2() << endl;
			
			if((traverse->frame_num() == 10) && (traverse->strike() || traverse->spare())) {
				cout << " Score 3: " << traverse->score3() << endl;
			}
			traverse = traverse->next_frame();
		}

		int finalScore = current_game_total(playerFramePointers[i]);
		cout << endl;
		cout << "Total Game Score for Player " << (i + 1) << ": " << finalScore << endl << endl;
	}
	

}
