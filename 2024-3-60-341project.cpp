
#include <iostream>
#include <string>
using namespace std;

#define N 11
#define INF 999999

string name[N] = {
    "CSE", "EEE", "GEB", "BBA", "Cafeteria",
    "Library", "Laboratory", "Admission",
    "Admin", "AB1", "AB2"
};

int road[N][N], d[N][N];
int parent[N], key[N];
bool used[N];
int mst[N][N];
int odd[N], oddCount = 0;
int currentMatch[N], bestMatch[N];
int bestCost = INF;
int circuit[30], circuitCount = 0;

void addRoad(int a, int b, int w)
{
    road[a][b] = w;
    road[b][a] = w;
}

// Create 24 roads here
void createRoads()
{
    addRoad(0,1,120);
    addRoad(0,6,90);
    addRoad(0,9,150);
    addRoad(1,2,110);
    addRoad(1,6,80);
    addRoad(1,9,100);
    addRoad(2,3,130);
    addRoad(2,4,160);
    addRoad(2,10,140);
    addRoad(3,4,90);
    addRoad(3,7,170);
    addRoad(4,5,100);
    addRoad(4,10,120);
    addRoad(5,6,110);
    addRoad(5,7,140);
    addRoad(5,8,180);
    addRoad(6,9,100);
    addRoad(6,8,160);
    addRoad(7,8,90);
    addRoad(7,10,200);
    addRoad(8,9,130);
    addRoad(8,10,110);
    addRoad(9,10,100);
    addRoad(1,8,210);
}

void floyd()
{
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            d[i][j]=road[i][j];

    for(int k=0;k<N;k++)
        for(int i=0;i<N;i++)
            for(int j=0;j<N;j++)
                if(d[i][k]!=INF && d[k][j]!=INF &&
                   d[i][k]+d[k][j]<d[i][j])
                    d[i][j]=d[i][k]+d[k][j];
}


// Prim's MST
bool prim()
{
    for(int i=0;i<N;i++)
    {
        key[i]=INF;
        used[i]=false;
        parent[i]=-1;
    }

    key[0]=0;

    for(int i=0;i<N;i++)
    {
        int u=-1;

        for(int j=0;j<N;j++)
            if(!used[j] && (u==-1 || key[j]<key[u]))
                u=j;

        if(u==-1 || key[u]==INF)
            return false;

        used[u]=true;

        for(int v=0;v<N;v++)
            if(!used[v] && d[u][v]<key[v])
            {
                key[v]=d[u][v];
                parent[v]=u;
            }
    }

    for(int i=1;i<N;i++)
    {
        mst[i][parent[i]]++;
        mst[parent[i]][i]++;
    }

    return true;
}

// Find odd degree vertices
void findOdd()
{
    for(int i=0;i<N;i++)
    {
        int degree=0;

        for(int j=0;j<N;j++)
            degree+=mst[i][j];

        if(degree%2!=0)
            odd[oddCount++]=i;
    }
}

// Minimum weight matching using backtracking
void matching(int mask, int cost)
{
    if(cost>=bestCost)
        return;

    if(mask==(1<<oddCount)-1)
    {
        bestCost=cost;

        for(int i=0;i<oddCount;i++)
            bestMatch[i]=currentMatch[i];

        return;
    }

    int i=0;
    while(mask&(1<<i))
        i++;
    for(int j=i+1;j<oddCount;j++)
    {
        if(!(mask&(1<<j)))
        {
            currentMatch[i]=j;
            currentMatch[j]=i;

            matching(mask|(1<<i)|(1<<j),
                     cost+d[odd[i]][odd[j]]);

            currentMatch[i]=-1;
            currentMatch[j]=-1;
        }
    }
}


// Add matching edges
void addMatching()
{
    for(int i=0;i<oddCount;i++)
    {
        int j=bestMatch[i];
        if(i<j)
        {
            mst[odd[i]][odd[j]]++;
            mst[odd[j]][odd[i]]++;
        }
    }
}


// Euler circuit
void euler(int u)
{
    for(int v=0;v<N;v++)
    {
        while(mst[u][v]>0)
        {
            mst[u][v]--;
            mst[v][u]--;

            euler(v);
        }
    }
    circuit[circuitCount++]=u;
}


int main()
{

    for(int i=0;i<N;i++)
    {
        for(int j=0;j<N;j++)
        {
            road[i][j]=(i==j)?0:INF;
            d[i][j]=INF;
            mst[i][j]=0;
        }

        currentMatch[i]=-1;
        bestMatch[i]=-1;
    }

    createRoads();
    floyd();

    int start;
    cout<<"UNIVERSITY CAMPUS NAVIGATION\n\n";
    for(int i=0;i<N;i++)
        cout<<i<<" - "<<name[i]<<endl;

    cout<<"\nSelect starting location (0-10): ";
    cin>>start;

    if(start<0 || start>=N)
    {
        cout<<"Invalid location!";
        return 0;
    }

    // Step 1: Minimum Spanning Tree
    if(!prim())
    {
        cout<<"Campus is disconnected!";
        return 0;
    }

    // Step 2: Find odd vertices
    findOdd();

    // Step 3: Minimum weight matching
    matching(0,0);
    if(bestCost==INF)
    {
        cout<<"Matching failed!";
        return 0;
    }

    // Step 4: Add matching edges
    addMatching();

    // Step 5: Euler circuit
    euler(start);

    // Reverse circuit
    for(int i=0;i<circuitCount/2;i++)
    {
        int temp=circuit[i];
        circuit[i]=circuit[circuitCount-1-i];
        circuit[circuitCount-1-i]=temp;
    }

    // Step 6: Remove repeated locations
    bool seen[N]={false};
    int route[N+1], count=0;

    for(int i=0;i<circuitCount;i++)
    {
        if(!seen[circuit[i]])
        {
            route[count++]=circuit[i];
            seen[circuit[i]]=true;
        }
    }

    route[count++]=start;

    // Step 7: Display final route
    int total=0;

    cout<<"\n\nFINAL VISITING SEQUENCE\n\n";

    for(int i=0;i<count;i++)
    {
        cout<<name[route[i]];

        if(i<count-1)
        {
            cout<<" -> ";
            total+=d[route[i]][route[i+1]];
        }
    }
    cout<<"\n\nTotal Walking Distance: "
        <<total<<" meters\n";

    return 0;
}
