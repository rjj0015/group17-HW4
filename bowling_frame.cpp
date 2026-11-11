#include "bowling_frame.h"
#include <random>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	score3_ = 0;
	strike_ = false;
	spare_ = false;
	frame_num_ = fnum;
	frame_score_ = 0;

	next_frame_ = NULL;
	prev_frame_ = NULL;

}

Bowling_Frame::~Bowling_Frame()
{
	free(next_frame_);
	free(prev_frame_);
}

Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

int Bowling_Frame::score3()				{ return score3_; }
void Bowling_Frame::score3( int score )	{ score3_ = score; }

bool Bowling_Frame::strike() 			{ return strike_; }
void Bowling_Frame::strike(bool value )	{ strike_ = value; }

bool Bowling_Frame::spare() 			{ return spare_; }
void Bowling_Frame::spare(bool value )	{ spare_ = value; }

int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_; 
}

void Bowling_Frame::update_scores()
{
	std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);

	if (!roll_one_)
	{
		score1_ = dist10(rng);
		roll_one_ = true;

		if(score1_ == 10) {
			strike_ = true; 
			//allows for extra rolls when in frame 10
			if(frame_num_ < 10) {
				roll_two_ = true;
			}
		}
	}
	else if (!roll_two_) 	
	{
		//ensures that for frame ten the max roll can be another strike
		int maxPins;
		if(frame_num_ == 10 && strike_) {
			maxPins = 10;
		} 
		else {
			maxPins = 10 - score1_;
		}
		std::uniform_int_distribution<std::mt19937::result_type> distX(0,maxPins);
		score2_ = distX(rng); 
		roll_two_ = true;

		if (!strike_ && (score1_ + score2_ == 10)) spare_ = true;

		//calculate frame score for frame 10 when no strike or spare
		if((frame_num_ == 10) && !strike_ && !spare_) {
			frame_score_ = score1_ + score2_;
		}

	} //Creates a third roll only if a spare or strike had occured in Frame 10
	else if(frame_num_ == 10 && (strike_ || spare_) && !roll_three_) {
		//generates correct amount of pins avaible for third roll
		int maxPins;
		if(score2_ == 10 || spare_) {
			maxPins = 10;
		} 
		else {
			maxPins = 10 - score2_;
		}
		std::uniform_int_distribution<std::mt19937::result_type> distX(0,maxPins);
		roll_three_ = true;
		score3_ = distX(rng);
		
		//Goes ahead and calculates frame score for Frame 10
		frame_score_ = score1_ + score2_ + score3_;

	} //recursive call to next frame if exists
	else if (next_frame_) 	next_frame_->update_scores();

	//calculate frame score with bonus from strikes and spares for frames 1-9 (10 already calculated)
	if (roll_one_ && roll_two_ && frame_num_ < 10) {
		int base_score = score1_ + score2_;
		
		if (strike_ && next_frame_->roll_one_) {
			//add score1 to bonus
			int bonusScore = next_frame_->score1_;
			//checks if next frame was a strike also
			if (next_frame_->strike_) {
				//for when frame 9 and 10 both have strikes, so roll two of 10 is used
				if (next_frame_->frame_num_ == 10 && next_frame_->roll_two_) {
					bonusScore += next_frame_->score2_;
					frame_score_ = 10 + bonusScore;
				}
				else if (next_frame_->next_frame_ && next_frame_->next_frame_->roll_one_) {
					//adds roll1 from next-next frame to bonus
					bonusScore += next_frame_->next_frame_->score1_;
					frame_score_ = 10 + bonusScore;
				}
			}
			else if (next_frame_->roll_two_) {
				//adds score2 to bonus
				bonusScore += next_frame_->score2_;
				frame_score_ = 10 + bonusScore;
			}
		} else if (spare_ && next_frame_->roll_one_) {
			frame_score_ = 10 + next_frame_->score1_;
		} else if (!strike_ && !spare_) {
			frame_score_ = base_score;
		}
	}
}


