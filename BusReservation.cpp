#include<iostream>
#include<cstring>
#include<cstdlib>
#include<iomanip>
#include<ctime>

using namespace std;

static int busCount = 0;

class BusReservation
{
    char busnumber[20];
    char driver[20];
    char arrival[10];
    char depart[10];
    char from[20];
    char to[20];
    char seat[8][4][20];
    float farePerSeat;
    float distance;

public:
    void install();
    void seatAllotment();
    void cancelReservation();
    void empty();
    void show();
    void busAvail();
    void position(int i);
    void fareCalculator();
    void searchByRoute();
    void generateTicket();
    int countEmptySeats(int busIndex);
} bus[10];

void vline(char ch)
{
    for(int i=0;i<60;i++)
        cout<<ch;
    cout<<endl;
}

void BusReservation::install()
{
    cout<<"Enter Bus No: ";
    cin>>bus[busCount].busnumber;

    cout<<"Enter Driver Name: ";
    cin>>bus[busCount].driver;

    cout<<"Arrival Time: ";
    cin>>bus[busCount].arrival;

    cout<<"Departure Time: ";
    cin>>bus[busCount].depart;

    cout<<"From: ";
    cin>>bus[busCount].from;

    cout<<"To: ";
    cin>>bus[busCount].to;

    cout<<"Distance (in km): ";
    cin>>bus[busCount].distance;

    cout<<"Fare Per Seat: ";
    cin>>bus[busCount].farePerSeat;

    bus[busCount].empty();

    busCount++;

    cout<<"\nBus Added Successfully!\n";
}

void BusReservation::empty()
{
    for(int i=0;i<8;i++)
    {
        for(int j=0;j<4;j++)
        {
            strcpy(seat[i][j],"Empty");
        }
    }
}

int BusReservation::countEmptySeats(int busIndex)
{
    int count = 0;
    for(int i=0;i<8;i++)
    {
        for(int j=0;j<4;j++)
        {
            if(strcmp(bus[busIndex].seat[i][j],"Empty")==0)
                count++;
        }
    }
    return count;
}

void BusReservation::seatAllotment()
{
    char number[20];
    int seatNo;

    cout<<"Enter Bus No: ";
    cin>>number;

    int n;

    for(n=0;n<busCount;n++)
    {
        if(strcmp(bus[n].busnumber,number)==0)
            break;
    }

    if(n==busCount)
    {
        cout<<"Bus Not Found!\n";
        return;
    }

    cout<<"Enter Seat Number (1-32): ";
    cin>>seatNo;

    if(seatNo<1 || seatNo>32)
    {
        cout<<"Invalid Seat Number!\n";
        return;
    }

    int row = (seatNo-1)/4;
    int col = (seatNo-1)%4;

    if(strcmp(bus[n].seat[row][col],"Empty")==0)
    {
        cout<<"Enter Passenger Name: ";
        cin>>bus[n].seat[row][col];

        cout<<"Seat Reserved Successfully!\n";
        cout<<"Fare: Rs. "<<bus[n].farePerSeat<<endl;
    }
    else
    {
        cout<<"Seat Already Reserved!\n";
    }
}

void BusReservation::cancelReservation()
{
    char number[20];
    int seatNo;

    cout<<"Enter Bus No: ";
    cin>>number;

    int n;

    for(n=0;n<busCount;n++)
    {
        if(strcmp(bus[n].busnumber,number)==0)
            break;
    }

    if(n==busCount)
    {
        cout<<"Bus Not Found!\n";
        return;
    }

    bus[n].position(n);

    cout<<"\nEnter Seat Number to Cancel (1-32): ";
    cin>>seatNo;

    if(seatNo<1 || seatNo>32)
    {
        cout<<"Invalid Seat Number!\n";
        return;
    }

    int row = (seatNo-1)/4;
    int col = (seatNo-1)%4;

    if(strcmp(bus[n].seat[row][col],"Empty")==0)
    {
        cout<<"This Seat is Already Empty!\n";
    }
    else
    {
        cout<<"Cancelling reservation for: "<<bus[n].seat[row][col]<<endl;
        strcpy(bus[n].seat[row][col],"Empty");
        cout<<"Reservation Cancelled Successfully!\n";
    }
}

void BusReservation::show()
{
    char number[20];

    cout<<"Enter Bus No: ";
    cin>>number;

    int n;

    for(n=0;n<busCount;n++)
    {
        if(strcmp(bus[n].busnumber,number)==0)
            break;
    }

    if(n==busCount)
    {
        cout<<"Bus Not Found!\n";
        return;
    }

    vline('*');

    cout<<"Bus No      : "<<bus[n].busnumber<<endl;
    cout<<"Driver      : "<<bus[n].driver<<endl;
    cout<<"Arrival     : "<<bus[n].arrival<<endl;
    cout<<"Departure   : "<<bus[n].depart<<endl;
    cout<<"From        : "<<bus[n].from<<endl;
    cout<<"To          : "<<bus[n].to<<endl;
    cout<<"Distance    : "<<bus[n].distance<<" km"<<endl;
    cout<<"Fare/Seat   : Rs. "<<bus[n].farePerSeat<<endl;

    vline('*');

    bus[n].position(n);
}

void BusReservation::position(int l)
{
    int seatNo=1;
    int emptySeats=0;

    cout<<"\nSeat Status:\n\n";

    for(int i=0;i<8;i++)
    {
        for(int j=0;j<4;j++)
        {
            cout.width(3);
            cout<<seatNo<<": ";

            cout.width(10);
            cout<<bus[l].seat[i][j]<<"   ";

            if(strcmp(bus[l].seat[i][j],"Empty")==0)
                emptySeats++;

            seatNo++;
        }
        cout<<endl;
    }

    cout<<"\nAvailable Seats : "<<emptySeats<<endl;
}

void BusReservation::busAvail()
{
    if(busCount==0)
    {
        cout<<"No Buses Available.\n";
        return;
    }

    for(int n=0;n<busCount;n++)
    {
        vline('-');

        cout<<"Bus No      : "<<bus[n].busnumber<<endl;
        cout<<"Driver      : "<<bus[n].driver<<endl;
        cout<<"Arrival     : "<<bus[n].arrival<<endl;
        cout<<"Departure   : "<<bus[n].depart<<endl;
        cout<<"From        : "<<bus[n].from<<endl;
        cout<<"To          : "<<bus[n].to<<endl;
        cout<<"Distance    : "<<bus[n].distance<<" km"<<endl;
        cout<<"Fare/Seat   : Rs. "<<bus[n].farePerSeat<<endl;
        cout<<"Empty Seats : "<<countEmptySeats(n)<<"/32"<<endl;

        vline('-');
    }
}

void BusReservation::fareCalculator()
{
    char number[20];
    int numSeats;

    cout<<"Enter Bus No: ";
    cin>>number;

    int n;

    for(n=0;n<busCount;n++)
    {
        if(strcmp(bus[n].busnumber,number)==0)
            break;
    }

    if(n==busCount)
    {
        cout<<"Bus Not Found!\n";
        return;
    }

    cout<<"Enter Number of Seats: ";
    cin>>numSeats;

    if(numSeats<1 || numSeats>32)
    {
        cout<<"Invalid Number of Seats!\n";
        return;
    }

    float totalFare = bus[n].farePerSeat * numSeats;
    float tax = totalFare * 0.05;
    float grandTotal = totalFare + tax;

    vline('=');
    cout<<"         FARE CALCULATION\n";
    vline('=');
    cout<<"Bus No        : "<<bus[n].busnumber<<endl;
    cout<<"Route         : "<<bus[n].from<<" -> "<<bus[n].to<<endl;
    cout<<"Distance      : "<<bus[n].distance<<" km"<<endl;
    cout<<"Fare/Seat     : Rs. "<<fixed<<setprecision(2)<<bus[n].farePerSeat<<endl;
    cout<<"No. of Seats  : "<<numSeats<<endl;
    vline('-');
    cout<<"Subtotal      : Rs. "<<fixed<<setprecision(2)<<totalFare<<endl;
    cout<<"Tax (5%)      : Rs. "<<fixed<<setprecision(2)<<tax<<endl;
    cout<<"Grand Total   : Rs. "<<fixed<<setprecision(2)<<grandTotal<<endl;
    vline('=');
}

void BusReservation::searchByRoute()
{
    char source[20], destination[20];
    bool found = false;

    cout<<"Enter Source: ";
    cin>>source;

    cout<<"Enter Destination: ";
    cin>>destination;

    cout<<"\nSearching for buses from "<<source<<" to "<<destination<<"...\n\n";

    for(int n=0;n<busCount;n++)
    {
        // Case-insensitive comparison
        bool sourceMatch = (strcasecmp(bus[n].from, source) == 0);
        bool destMatch = (strcasecmp(bus[n].to, destination) == 0);

        if(sourceMatch && destMatch)
        {
            found = true;
            vline('-');
            cout<<"Bus No      : "<<bus[n].busnumber<<endl;
            cout<<"Driver      : "<<bus[n].driver<<endl;
            cout<<"Arrival     : "<<bus[n].arrival<<endl;
            cout<<"Departure   : "<<bus[n].depart<<endl;
            cout<<"From        : "<<bus[n].from<<endl;
            cout<<"To          : "<<bus[n].to<<endl;
            cout<<"Distance    : "<<bus[n].distance<<" km"<<endl;
            cout<<"Fare/Seat   : Rs. "<<bus[n].farePerSeat<<endl;
            cout<<"Empty Seats : "<<countEmptySeats(n)<<"/32"<<endl;
            vline('-');
        }
    }

    if(!found)
    {
        cout<<"No buses found for this route!\n";
    }
}

void BusReservation::generateTicket()
{
    char number[20];
    int seatNo;

    cout<<"Enter Bus No: ";
    cin>>number;

    int n;

    for(n=0;n<busCount;n++)
    {
        if(strcmp(bus[n].busnumber,number)==0)
            break;
    }

    if(n==busCount)
    {
        cout<<"Bus Not Found!\n";
        return;
    }

    cout<<"Enter Seat Number (1-32): ";
    cin>>seatNo;

    if(seatNo<1 || seatNo>32)
    {
        cout<<"Invalid Seat Number!\n";
        return;
    }

    int row = (seatNo-1)/4;
    int col = (seatNo-1)%4;

    if(strcmp(bus[n].seat[row][col],"Empty")==0)
    {
        cout<<"This Seat is Not Reserved!\n";
        return;
    }

    // Get current time
    time_t now = time(0);
    char* dt = ctime(&now);

    // Generate random ticket number
    int ticketNo = rand() % 90000 + 10000;

    cout<<"\n";
    vline('=');
    cout<<"              BUS TICKET\n";
    vline('=');
    cout<<"Ticket No     : TKT"<<ticketNo<<endl;
    cout<<"Date/Time     : "<<dt;
    vline('-');
    cout<<"Passenger     : "<<bus[n].seat[row][col]<<endl;
    cout<<"Bus No        : "<<bus[n].busnumber<<endl;
    cout<<"Seat No       : "<<seatNo<<endl;
    vline('-');
    cout<<"From          : "<<bus[n].from<<endl;
    cout<<"To            : "<<bus[n].to<<endl;
    cout<<"Distance      : "<<bus[n].distance<<" km"<<endl;
    vline('-');
    cout<<"Departure     : "<<bus[n].depart<<endl;
    cout<<"Arrival       : "<<bus[n].arrival<<endl;
    cout<<"Driver        : "<<bus[n].driver<<endl;
    vline('-');
    cout<<"Fare          : Rs. "<<fixed<<setprecision(2)<<bus[n].farePerSeat<<endl;
    cout<<"Tax (5%)      : Rs. "<<fixed<<setprecision(2)<<bus[n].farePerSeat*0.05<<endl;
    cout<<"Total         : Rs. "<<fixed<<setprecision(2)<<bus[n].farePerSeat*1.05<<endl;
    vline('=');
    cout<<"        Thank You! Have a Safe Journey!\n";
    vline('=');
}

int main()
{
    int ch;

    srand(time(0)); // Seed for random ticket numbers

    while(1)
    {
        cout<<"\n";
        vline('=');
        cout<<"          BUS RESERVATION SYSTEM\n";
        vline('=');

        cout<<"1. Install Bus\n";
        cout<<"2. Reservation\n";
        cout<<"3. Show Bus Details\n";
        cout<<"4. Available Buses\n";
        cout<<"5. Cancel Reservation\n";
        cout<<"6. Fare Calculator\n";
        cout<<"7. Search Bus By Route\n";
        cout<<"8. Generate Ticket\n";
        cout<<"9. Exit\n";

        cout<<"\nEnter Choice: ";
        cin>>ch;

        switch(ch)
        {
            case 1:
                bus[busCount].install();
                break;

            case 2:
                bus[0].seatAllotment();
                break;

            case 3:
                bus[0].show();
                break;

            case 4:
                bus[0].busAvail();
                break;

            case 5:
                bus[0].cancelReservation();
                break;

            case 6:
                bus[0].fareCalculator();
                break;

            case 7:
                bus[0].searchByRoute();
                break;

            case 8:
                bus[0].generateTicket();
                break;

            case 9:
                cout<<"\nThank you for using Bus Reservation System!\n";
                exit(0);

            default:
                cout<<"Invalid Choice!\n";
        }
    }

    return 0;
}
