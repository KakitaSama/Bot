#include <vector>
#include <iostream>

class Nim
{
    private:
    std::vector<int> piles;
    public:
    Nim(unsigned int n); 
    void display();
    void take_stones(unsigned int idx,unsigned int idy);
    bool game_status() const;
    void player_turn();
    void bot_turn();
};

Nim::Nim(unsigned int n)
{
    piles = std::vector<int>(n, n);
}
bool Nim::game_status() const
{
    for(int i = 0 ; i < piles.size() ; i++)
    {
        if(piles[i] != 0)
        return true;
    }
    return (false);
}
void Nim::player_turn()
{
    while(true)
    {
        int idx = -1, idy = -1;
        while(true)
        {
            std::cout<<"Your turn, Choose pile index from 1 to 9"<<std::endl;
            int d;
            std::cin>>d;
            if(d < 1 || d > 9)
            {
                std::cout<<"No pile with this index!!!"<<std::endl;
            }
            else if(piles[d-1] == 0)
            {
                std::cout<<"This pile is empty!!!"<<std::endl;
            }
            else
            {
                idx = d-1;
                break;
            }
        }
        while(true)
        {
            std::cout<<"Now, Choose how many stones you want to remove from 1 to "<<piles[idx]<<" ?"<<std::endl;
            unsigned int d;
            std::cin>>d;
            if(piles[idx] < d || d < 1)
            std::cout<<"number of stones is out of range !!!"<<std::endl;
            else
            {
                idy = d;
                break;
            }
        }
        take_stones(idx+1, idy);
        break;
    }
    std::cout<<"\n";
    display();
    std::cout<<"\n";
}

void Nim::bot_turn()
{
    std::cout<<"Bot took ";
    int xor_sum = 0;
    for(int i = 0 ; i < piles.size() ; i++)
    xor_sum ^= piles[i];
    if(xor_sum == 0)
    {
        for(int i = 0 ; i < piles.size() ; i++)
        {
            if(piles[i] > 0)
            {
                take_stones(i+1,1);
                std::cout<<"1 stone from "<<i+1<<std::endl;
                break;
            }
        }
    }
    else
    {
        int x = -1,y = -1;
        for(int i = 0 ; i < piles.size() ; i++)
        {
            for(int j = 1 ; j <= piles[i] ; j++)
            {
                if(((xor_sum^piles[i])^(piles[i]-j)) == 0)
                {
                    x = i+1;
                    y = j;
                    break;
                }
            }
            if(x != -1)
            break;
        }
        std::cout<<y<<" stone from "<<x<<std::endl;
        take_stones(x,y);
    }
    std::cout<<"\n";
    display();
}


void Nim::take_stones(unsigned int idx,unsigned int idy)
{
    if(idx < 1 || idx > piles.size())
    {
        std::cout<<"No pile with this index!!!"<<std::endl;
        return;
    }
    if(piles[idx-1] < idy)
    {
        std::cout<<"pile :"<<idx<<" only has"<<piles[idx-1]<<" !!!"<<std::endl;
        return;
    }
    piles[idx-1] -= idy;
}

void Nim::display()
{
    for(int i = 0 ; i < piles.size() ; i++)
    {
        std::cout<<"("<<piles[i]<<")";
        if(i+1 < piles.size())
        std::cout<<" ";
        else
        std::cout<<"\n";
    }
    for(int i = 9; i >= 1 ; i--)
    {
        for(int j = 0; j < 9 ; j++)
        {
            if(piles[j] >= i)
            std::cout<<" O ";
            else
            std::cout<<"   ";
            if(j+1 < piles.size())
            std::cout<<" ";
            else
            std::cout<<"\n";
        }
    }
    std::cout<<"\n";
    for(int i = 1 ; i <= piles.size() ; i++)
    {
        std::cout<<" "<<i<<" ";
        if(i < piles.size())
        std::cout<<" ";
        else
        std::cout<<"\n";
    }
}

int main()
{
    Nim A(9);
    A.display();
    std::cout<<"\n";
    int i = 0;
    while(A.game_status())
    {
        if(i%2 == 0)
            A.player_turn();
        else
            A.bot_turn();
        i++;
    }
    if(i%2 == 1)
        std::cout<<"OOOOOOOooooooooooooh You beated BOT!!!!!!!"<<std::endl;
    else
        std::cout<<"O o ooo BOT beated you!!! i think simple thinking is difficult for you"<<std::endl;
}