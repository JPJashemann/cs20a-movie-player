#include <iostream>
#include <fstream>
#include <sstream>

#include "movie.h"

MoviePlayer::MoviePlayer(std::string filmName)
{
    if (filmName.empty())
    {
        throw std::invalid_argument("Invalid file name inputted");
    }

    mFilmName = filmName;
    mFilm.clear();
    currFrameNum = 0;
    loadTape();
    pos = mFilm.begin();
}

MoviePlayer::~MoviePlayer()
{
    mFilm.clear();
}

void MoviePlayer::goFwrd()
{
    if (currFrameNum < mFilm.size())
    {
        ++pos;
        ++currFrameNum;
    }
}

void MoviePlayer::goBack()
{
    if (currFrameNum > 1)
    {
        --pos;
        --currFrameNum;
    }
}

void MoviePlayer::rewind()
{
    pos = mFilm.begin();
    currFrameNum = 1;
}

std::string MoviePlayer::getCurrFrame()
{
    if (pos != mFilm.end() && currFrameNum != 0)
    {
        return *pos;
    }

    return "";
}

void MoviePlayer::delCurrFrame()
{
    if (currFrameNum < mFilm.size() - 1)
    {
        pos = mFilm.erase(pos);
    }
}

void MoviePlayer::copyCurrFrame()
{
    if (!mFilm.empty())
    {
        mFilm.insert(pos, *pos);
        --pos;
    }
}

unsigned MoviePlayer::getCurrFrameNum() const
{
    return currFrameNum;
}

unsigned int MoviePlayer::getNumFrames() const
{
    return mFilm.size();
}

unsigned int MoviePlayer::getFrameSize() const
{
    return FRAMESIZE;
}

void MoviePlayer::loadTape()
{
    std::ifstream file(mFilmName);
    std::string line;
    std::string frame;
    int frameCount = 0;
    int lineCount = 0;

    if (!file.is_open())
    {
        throw std::invalid_argument("Invalid file name in load tape function " + mFilmName);
    }

    while (std::getline(file, line))
    {
        if (std::isdigit(line[0]) || std::isdigit(line[0]) && std::isdigit(line[1]))
        {
            frameCount = std::stoi(line);
        }
        else if (line.back() == '\\')
        {
            line += " ";
            frame += line + "\n";
            lineCount++;
        }
        else
        {
            frame += line + "\n";
            lineCount++;
        }

        if (lineCount == FRAMESIZE)
        {
            for (int i = 0; i < frameCount; i++)
            {
                mFilm.push_back(frame);
            }

            frame.clear();
            lineCount = 0;
        }
    }

    currFrameNum++;
}
