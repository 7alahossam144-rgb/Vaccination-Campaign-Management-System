#include <iostream>
#include<string>
#include "WaitingQueue.h"
#include "RecentCompletedVisits.h"
#include "BST.h"
#include"StationList.h"
#include "CampaignOp.h"
using namespace std;


int main()
{
    BST visitors;
    WaitingQueue waiting;
    RecentCompletedVisits vaccinated;
    station_list stations;
    for(char i = 'A' ; i < 'F' ; i++)
    {
        string Name = "station " + string(1 ,i);
        stations.insert(Name); 
    } 
    

    cout << "============== Vaccination Campaign ==============\n";
    cout << "\nVaccination campaign system started with 5 available stations.\n";
    bool run = true;
    while(run)
    {
        Menu();
        int option;

        cout << "\nSelect an option: " ; 
        if(!(cin >> option))
        {
            cin.clear();
            cin.ignore(10000 , '\n');
            cout << "Please Select a number from 0 to 18\n";
        } 
        else
        {
            switch(option)
            {
                case 1: add_vis(visitors , waiting); break;
                case 2: vacc_vis(visitors , waiting , vaccinated , stations); break;
                case 3:
                { 
                    int id;
                    cout << "Visitor ID: ";
                    if(!validId(id)) continue;
                    BST::node_B * found = visitors.search(id);
                    if(found != nullptr) print_vis_data(found->val);
                    else cout << "Visitor ID not found.\n";
                    break;
                }
                case 4: UpdateInfo(visitors , waiting , vaccinated); break;
                case 5: del_vis(visitors , waiting , vaccinated); break;
                case 6: cout << "Number of waiting visitors: " << waiting.sizeQ() << '\n'; break;
                case 7: waiting.display_Q(); break;
                case 8: cout << "Number of recent vaccinated visitors: " << vaccinated.sizeS() << '\n'; break;
                case 9: vaccinated.display_S(); break;
                case 10: vaccinated.Top() ; break;    
                case 11: vaccinated.pop(); break;
                case 12: visitors.inorder(visitors.root); break;
                case 13: Sort_by_age(visitors); break;
                case 14:
                {
                    string name;
                    cout << "Station name: ";
                    cin.clear();
                    cin.ignore(10000 , '\n');
                    if(!validSt(name)) continue;
                    else if(stations.find(name) != nullptr)
                    {
                        cout << "Station name must be unique.\n";
                        continue;
                    }
                    stations.insert(name);
                    cout << "Station added as available.\n";
                    break;      
                }
                case 15: stations.display_L(); break;
                case 16: Free(stations); break;
                case 17: 
                {
                    stations.display_L();
                    string name;
                    cout << "Station name to delete: ";
                    cin.clear();
                    cin.ignore(10000 , '\n');
                    if(!validSt(name)) continue;
                    station_list:: node_L* to_del = stations.find(name);
                    if(to_del == nullptr) cout << "Station not found.\n";
                    else if(to_del->status == "busy") cout << "You can not delete a busy station.\n";
                    else stations.Delete(name);
                    break;              
                }
                case 18:
                {
                    string name;
                    cout << "Station name to search: ";
                    cin.clear();
                    cin.ignore(10000 , '\n');
                    if(validSt(name))
                    {
                        station_list::node_L* to_ser = stations.find(name);
                        if(to_ser != nullptr) cout << "station: " << to_ser->name << " | status: " << to_ser->status << '\n';
                        else cout <<"Station not found.\n";
                    }
                    break;
                }
                case 0: run = false; cout << "Exiting vaccination campaign system.\nGoodbye :)"; break;
                default : cout << "Please choose an option from 0 to 18.\n"; break;
            }
        }
    }
    return 0;
}

