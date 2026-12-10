#include "RecentCompletedVisits.h"
#include <iostream>
bool RecentCompletedVisits::isEmptyS(){
        if(top == nullptr) return true;
        return false;
    }
    int RecentCompletedVisits::sizeS(){return count_S;}
    void RecentCompletedVisits::push(visitor & vin)
    {
        top = new node_S{vin , top};
        count_S++;
    }
    void RecentCompletedVisits::pop()
    {
        if(isEmptyS()){cout << "Vaccination history is already empty. nothing to remove.\n"; return;}
        node_S * curr_vis = top;
        top = top->next;
        cout << "latest vaccination entry was removed:\n";
        print_vis_data(curr_vis->val);
        cout <<"The visitor remains registered as vaccinated , only the history entry was removed.\n";
        delete curr_vis;
        count_S--;
    }
    void RecentCompletedVisits::Top()
    {
        if(isEmptyS()){ cout << "Vaccination history is empty, no recent entries.\n";
            cout << "You can Choose 12 to display all system registrations or 3 to search for a specific visitor.\n" ;return;}
        cout << "Most recent vaccinated visitor:\n";
        print_vis_data(top->val);
    }

    void RecentCompletedVisits::remove_from_records_S(int id){
     node_S * prv =  nullptr; node_S * temp = top;
     while(temp != nullptr && temp->val.id != id){
        prv = temp;
        temp = temp-> next;
     }
     if(temp == nullptr) return;
     if(prv != nullptr) prv-> next = temp->next;
     else if(prv == nullptr) top = temp->next;
     delete temp;
      count_S--;  
    }

    void RecentCompletedVisits::display_S()
    {
        if(isEmptyS()){cout << "There is no recent vaccinated entries.\n"; return;}
        cout << "\nRecent vaccinated visitors: \n";
        node_S *temp = top;
        while(temp != nullptr){
            print_vis_data(temp->val);
            temp = temp-> next; 
        }
    }
