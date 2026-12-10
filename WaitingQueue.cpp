#include "WaitingQueue.h"
#include<iostream>

bool WaitingQueue::isEmptyQ() {
        if (front == nullptr && rear == nullptr) return true;
        else return false;
    }

    int WaitingQueue::sizeQ() { return count_Q;}

    void WaitingQueue::enqueue(visitor& vin){
        node_Q* new_vis = new node_Q{vin , nullptr};
        if (rear == nullptr){front = new_vis; rear = new_vis;}       
        else{ rear->next = new_vis;
            rear = new_vis;
            new_vis->next = nullptr;
        }
        count_Q++;
    }

    void WaitingQueue::dequeue(visitor & vout)
    {
        node_Q * curr_vis = front;
        vout = curr_vis->val;
        front = front->next;
        delete curr_vis;
        count_Q--;
        if(front == nullptr) rear = nullptr;
    }

    void WaitingQueue::get_front(){
        if(isEmptyQ()){cout << "There is no visitors in the queue at the moment\n" ; return;}
        print_vis_data(front->val);

    }


    void WaitingQueue::remove_from_records_Q(int id){
     node_Q * prv =  nullptr; node_Q * temp = front;
     while(temp != nullptr && temp->val.id != id){
        prv = temp;
        temp = temp-> next;
     }
     if(temp == nullptr) return;
     if(prv != nullptr) prv-> next = temp->next;
     else if(prv == nullptr) front = temp->next;
     if(rear == temp) rear = prv;
     delete temp;
      count_Q--;  
    }
    void WaitingQueue::display_Q()
    {
        if(isEmptyQ()){cout << "The waiting queue is empty.\n"; return;}
        cout << "Waiting visitors: \n";
        node_Q *temp = front;
        while(temp != nullptr){
            print_vis_data(temp->val);
            temp = temp-> next; 
        }
    }