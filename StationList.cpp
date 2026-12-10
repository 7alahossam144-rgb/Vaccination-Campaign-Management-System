#include "StationList.h"
#include <iostream>
#include <algorithm>

station_list::node_L * station_list::find(string Sname)
 {
    node_L *temp = head;
    transform(Sname.begin() , Sname.end() , Sname.begin() , ::tolower);
    while(temp != nullptr)
    {      
        string curr_name = temp->name;
        transform(curr_name.begin() , curr_name.end() , curr_name.begin() , ::tolower);
        if(curr_name == Sname) return temp;
        temp = temp-> next;
    }
    return nullptr;
 }
 void station_list::insert(string Sname)
 {
    
    
    node_L * new_station = new node_L{Sname , "available" , nullptr};
    if(head == nullptr) head = new_station;
    else{
        tail->next = new_station;
    }
    tail = new_station;
    count_L++;

 }

 void station_list::Delete(string Sname)
 {
    node_L* prv = nullptr;
    node_L* temp = head;
    string curr_name ;
    transform(Sname.begin() , Sname.end(), Sname.begin() , ::tolower);

    while(temp != nullptr)
    {
        curr_name = temp->name;
        transform(curr_name.begin() , curr_name.end() , curr_name.begin() , ::tolower);
        if(curr_name != Sname)
        {
            prv = temp;
            temp = temp->next;    
        }
        else break;
        
    }
    if(temp == nullptr){cout << "Station not found.\n"; return;}
    if(prv != nullptr) prv->next = temp->next;
    else head = temp-> next;
    if(temp == tail)
    {
        tail = prv;
        if(tail != nullptr )tail->next = nullptr;
        
    }
    cout <<"Station was removed.\n";
    delete temp;
    count_L--;
 }
 station_list::node_L * station_list::fst_Available()
 {
    node_L * temp = head;
    while(temp != nullptr)
    {
        if(temp->status == "available") return temp;
        temp = temp-> next;
    }
    return nullptr;
 }
 
 int station_list::station_num(){return count_L;}
 void station_list::display_L()
 {
    if(head == nullptr){cout << "No stations are registered.\n"; return;}
    cout << "\nRegistered vaccination stations:\n";
    node_L* curr_station = head;
    while(curr_station != nullptr)
    {
        cout << "station: " << curr_station->name << " | status: " << curr_station->status << endl;
        curr_station = curr_station-> next;
    }
 }
 