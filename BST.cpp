#include "BST.h"
#include <iostream>

    BST::node_B* BST::get_node(visitor & vin)
    {
        node_B * new_node = new node_B{vin , nullptr , nullptr};
        return new_node;
    }
    BST::node_B* BST::get_succ(node_B* curr)
    {
        curr = curr-> right;
        while(curr != nullptr && curr->left != nullptr)
        {
            curr = curr->left;
        }
        return curr;
    } 
    BST::node_B* BST::search(int id)
    {
        node_B * temp = root;
        while(temp != nullptr)
        {
            if(id == temp->val.id) return temp;
            if(id < temp->val.id) temp = temp->left;
            else temp = temp->right;
        }
        return nullptr;
    }

 
    BST::node_B* BST::insert(node_B * curr_root , visitor &vin)
    { 
        if(curr_root == nullptr) {return get_node(vin);}
        if(vin.id < curr_root->val.id) curr_root->left = insert(curr_root->left , vin);
        else if(vin.id > curr_root->val.id) curr_root->right = insert(curr_root->right , vin);
        return curr_root;
    }

    BST::node_B* BST::Delete(node_B * curr_root , int id)
    {
        if(curr_root == nullptr) return curr_root;
        if(id < curr_root->val.id) curr_root->left = Delete(curr_root->left , id);
        else if(id > curr_root-> val.id) curr_root->right = Delete(curr_root->right , id);
        else
        {
            if(curr_root->left == nullptr)
            {
                node_B * temp = curr_root->right;
                delete curr_root;
                return temp;
            }
            if(curr_root->right == nullptr)
            {
                node_B * temp = curr_root->left;
                delete curr_root;
                return temp;
            }
            node_B * succ = get_succ(curr_root);
            curr_root->val = succ->val;
            curr_root->right =Delete(curr_root->right , succ->val.id);

        }
        return curr_root;
    }

    void BST::Update_vis(int id , const string & stat)
    {
        node_B * temp = search(id);
        if(temp != nullptr) temp->val.status = stat;
    }
    bool mas = true;
    void BST::inorder(node_B* temp)
    {
        if(temp == nullptr)
        {
            if(root == nullptr) cout << "There are no visitors in the records.\n";
             return;
        }
        if(mas) {cout << "\nAll visitors' records: \n"; mas = false;}
        inorder (temp->left); 
        print_vis_data(temp->val);
        inorder (temp->right);
        if(temp == root) mas = true; 
    }
    int BST::preorderCount(node_B* temp)
    {    
        if(temp == nullptr) return 0;
        return 1 + preorderCount (temp->left) + preorderCount (temp->right);; 
    }

    void BST::make_rec(node_B * temp , visitor * Sorted_vis , int &i)
    {
        if(temp == nullptr) return;
        make_rec(temp->left , Sorted_vis , i);
        make_rec(temp->right , Sorted_vis , i);
        Sorted_vis[i++] = temp->val;
    }