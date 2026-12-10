#include "CampaignOp.h"
#include <iostream>
#include <string>

bool validN(string s)
{
    bool letter = false;
    int n = s.length();  
    for(int i = 0 ; i < n ; i++)
    {
        if(isalpha(s[i])) letter = true;
        else if(! isalpha(s[i]) && s[i] != ' ' && s[i] != '-' && s[i] != '\'') return false;

    }
    return letter;
}
bool validId(int & id)
{
    if(!(cin >> id))
    {
        cin.clear();
        cin.ignore(10000 , '\n');
        cout << "Please enter a valid number\n";
        return false;
    }
    else if(id  < 1 || id > 999999999 )
    {
        cout << "ID must be a positive number consists at most 9 digits\n";
        return false;
    }
    return true;
}

bool validSt(string & name)
{
    if(!(getline(cin, name)) || name.empty())
    {
        cin.clear();
        cout << "please enter a valid station name.\n";
        return false;
    }
    size_t fst = name.find_first_not_of(" \t\n");
    if(fst == string:: npos){ cout << "please enter a valid station name.\n"; return false;}
    size_t lst = name.find_last_not_of(" \t\n");
    name = name.substr(fst , lst - fst + 1);
            
    return true;
}


void add_vis(BST & visitors , WaitingQueue & waiting)
{
    
    int id;
    cout << "Visitor ID: ";
    if(!validId(id)) return;
    if(visitors.search(id) != nullptr)
    {
        cout << "That visitor ID already exists.\n";
        return;
    }    
    
    cin.clear();
    cin.ignore(10000 , '\n');
    string name;
    cout << "Visitor name: ";
    if(!(getline(cin , name)) || !validN(name))
    {
       cout << "Name must contain letters and may use spaces , hyphens , or apostrophes only.\n";
       return;
    }
    int age;
    cout << "Visitor age: ";
    if(!(cin >> age) || age < 1 || age > 120)
    {
        cin.clear();
        cin.ignore(10000 , '\n');
        cout << "Age must be between 1 and 120.\n";
        return;
    }
    visitor p{id , name , age , "awaiting"};
    visitors.root = visitors.insert(visitors.root , p);
    if(visitors.search(id) != nullptr)
    {
        waiting.enqueue(p);
        cout << "Visitor registered and added to the waiting queue.\n";
    }
    else cout << "could not register visitor: ID is duplicated\n.";
}

void Free(station_list & stations )
{
   
    stations.display_L();      
    string name;
    cin.clear();
    cin.ignore(10000 , '\n');
    cout <<"Station name you want to free: ";
    if(validSt(name))
    {
        station_list ::node_L * st = stations.find(name);
        if(st == nullptr)
        {
            cout <<"Station not found.\n";
            return;
        }
        else{

            st = stations.find(name);
            if(st->status == "available")
            {
                cout << "This station is already available.\n";
                return;
            }
            st->status = "available";
            cout << st->name << " is now available.\n";
        }
    }
}
void vacc_vis(BST & visitors , WaitingQueue & waiting , RecentCompletedVisits & vaccinated , station_list& stations)
{
    visitor p;
    if(waiting.isEmptyQ()){cout << "No visitors are waiting at the moment.\n"; return;}
    station_list::node_L* st = stations.fst_Available();
    if(st == nullptr)
    {
        if(stations.count_L == 0)
        {
            cout << "There are no stations exist\n.";
           cout << "choose 14 to add a station or 0 to cancel.\n";
        }
        else
        {
            cout << "All stations are busy. visitor remains in the queue.\n";
            cout <<"choose 14 to add a station , 16 to free one or 0 to cancel.\n";
        }
        int choice;
        if(!(cin >> choice) || (choice != 0 && choice != 14 && choice != 16))
        {
            cin.clear();
            cin.ignore(10000 , '\n');
            cout <<"Invalid choice.\n";
            return;
        }
        if(choice == 14)
        {
            string name;
            cout << "New station name: ";
            cin.clear();
            cin.ignore(10000 , '\n');
             if(!validSt(name)) return;
             else if(stations.find(name) != nullptr)
            {
                cout << "Station name must be unique. try another name\n";
                return;
            }
             stations.insert(name);
            cout << "Station added as available.\n";
            st = stations.fst_Available();
        }
        else if(choice == 16)
        { 
            Free(stations); 
            st = stations.fst_Available();
            if(st == nullptr) return;
        }
        else{ cout << "Assignment cancelled.Visitor remains waiting.\n"; return;}
    }

    if(waiting.isEmptyQ()){cout << "There is no visitors to vaccinate\n" ;return;}
    waiting.dequeue(p);
    st->status = "busy";
    p.status = "vaccinated"; 
    visitors.Update_vis(p.id , "vaccinated");
     vaccinated.push(p);  
    cout << p.name << " with ID:" << p.id << " vaccinated at " << st->name << ". Station is now busy.\n"; 
    
}

void del_vis(BST &visitors ,WaitingQueue & waiting , RecentCompletedVisits & vaccinated)
{    
    int id;
    cout << "Visitor ID to delete: ";
    if(!validId(id)) return;
    if(visitors.search(id) == nullptr)
    {
        cout << "ID not found.\n";
        return;
    }
    else
    {
        visitors.root = visitors.Delete(visitors.root , id);
        vaccinated.remove_from_records_S(id);
        waiting.remove_from_records_Q(id); 
        cout << "Visitor deleted from all records.\n"; 
    }
}

void UpdateInfo(BST& visitors , WaitingQueue & waiting , RecentCompletedVisits& vaccinated)
{

    int Id;
    cout <<"Visitor ID to update: ";
    if(!validId(Id)) return;
    BST::node_B* found = visitors.search(Id);
    if(found == nullptr){ cout << "Visitor ID not found.\n"; return;}

    string Name;
    cin.clear();
    cin.ignore(10000 , '\n');
    cout << "Visitor name: ";
    if(!(getline(cin , Name)) || !validN(Name))
    {
       cout << "Name must contain letters and may use spaces , hyphens , or apostrophes only.\n";
       return;
    }
   
    int Age;
    cout << "Visitor age: ";
    if(!(cin >> Age) || Age < 1 || Age > 120)
    {
        cin.clear();
        cin.ignore(10000 , '\n');
        cout << "Age must be between 1 and 120.\n";
        return;
    }
    found->val.name = Name;
    found->val.age = Age;

    WaitingQueue::node_Q* tempQ = waiting.front;
    while(tempQ != nullptr)
    {
        if(tempQ->val.id == Id){ tempQ->val.name = Name; tempQ->val.age = Age; break;}
        tempQ = tempQ->next;
    }
    RecentCompletedVisits::node_S* tempS = vaccinated.top;
    while(tempS != nullptr)
    {
        if(tempS->val.id == Id){ tempS->val.name = Name; tempS->val.age = Age; break;}
        tempS = tempS->next;
    }
    cout << "Visitor data updated successfully.\n";
}

void Sort_by_age(BST & visitors)
{
    int n = visitors.preorderCount(visitors.root);
    if(n == 0){cout << "No visitors found.\n"; return;}
    visitor * Sorted_vis = new visitor[n];
    int idx = 0;
    visitors.make_rec( visitors.root, Sorted_vis , idx);
    for(int i = 0 ; i < n - 1 ; i++)
    {
        for(int j = 0 ; j < n - i - 1; j++)
        {
            if(Sorted_vis[j].age > Sorted_vis[j + 1].age 
                || (Sorted_vis[j].age == Sorted_vis[j + 1].age && Sorted_vis[j].id > Sorted_vis[j + 1].id))
            {
                visitor temp = Sorted_vis[j];
                Sorted_vis[j] = Sorted_vis[j + 1];
                Sorted_vis[j + 1] = temp;
            }
        }
    }

    cout << "Visitors sorted by age:\n";
    for(int i = 0 ; i < n ; i++) print_vis_data(Sorted_vis[i]);
    delete[] Sorted_vis;
}
void Menu()
{
    cout << "\n=============== Visitor Operations ===============\n"
    <<"1. Add visitor\n" << "2. Vaccinate next visitor\n"
    <<"3. Search for a visitor\n" << "4. Update visitor information\n"
    <<"5. Delete visitor from records\n" << "6. Number of awaiting visitors\n"
    <<"7. Waiting visitors queue\n" << "8. Recent vaccintions counts\n"
    <<"9. Recent vaccinated visitors\n" <<"10. latest vaccinated visitor in vaccination history\n"
    <<"11. Remove most recent entry from vaccination history\n"
    <<"12. All registered visitors(full records)\n" << "13. Display all visitors sorted by age\n"
    <<"\n=============== Station Operations ===============\n"
    <<"14. Add vaccination station\n" <<"15. All stations\n"
    <<"16. free a station\n" <<"17. Delete a station\n"
    <<"18. Search for a station\n" << "0. Exit\n";
}