#ifndef CAFEMOI_STATE_H
#define CAFEMOI_STATE_H

class State
{
public:

    virtual void resume()=0;

    virtual void exit()=0;

    virtual void input()=0;

    virtual void update()=0;

};

#endif
