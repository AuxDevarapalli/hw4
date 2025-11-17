#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance () const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;

protected:
    int8_t balance_;    // effectively a signed char
};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    // Add helper functions here
    void fixer(AVLNode<Key,Value>* holder);
    void leftR(AVLNode<Key,Value>* holder);
    void rightR(AVLNode<Key,Value>* holder);


};

/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &new_item)
{
    // TODO
    if(this->root_==NULL){
      AVLNode<Key,Value>* temp= new AVLNode<Key,Value>(new_item.first,new_item.second,NULL);
      this->root_=temp;
      return;
    }
    //same as my insert from bst
    AVLNode<Key,Value>* temp=static_cast<AVLNode<Key,Value>*>(this->root_);
    AVLNode<Key,Value>* trackp = nullptr;
    int turnVal=0;
    while(temp!=NULL){
      trackp=temp;
      if(temp->getKey()>new_item.first){
        temp=temp->getLeft();
      }
      else if(temp->getKey()<new_item.first){
        temp=temp->getRight();

      }
      else if(temp->getKey()==new_item.first){
        temp->setValue(new_item.second);
        return;
      }
      // AVLNode<Key,Value>* temp2=new AVLNode<Key,Value>(new_item.first,new_item.second,trackp);
      // if(trackp->getKey()>new_item.first){
      //   trackp->setLeft(temp2);
      //   turnVal+=1;

      // }
      // else if(new_item.first>trackp->getKey()){
      //   trackp->setRight(temp2);
      //   turnVal-=1;
      // }   
    }
    if(temp==NULL){
    AVLNode<Key,Value>* temp2=new AVLNode<Key,Value>(new_item.first,new_item.second,trackp);
    if(trackp->getKey()>new_item.first){
      trackp->setLeft(temp2);

    }
    else if(new_item.first>trackp->getKey()){
      trackp->setRight(temp2);
    }
    //temp or temp2?
    fixer(temp2);
    //AVLNode<Key,Value>* tempy = new AVLNode()
    }
    return;
    

}

template<class Key,class Value>
void AVLTree<Key,Value>::fixer(AVLNode<Key,Value>* holder){
  if(holder==NULL){
    return;
  }
  AVLNode<Key,Value>* par=holder->getParent();
  AVLNode<Key,Value>* temp=par;
  // if(holder==NULL){
  //   return;
  // }
  while(par!=NULL){
    if(par->getLeft()==holder){
      par->updateBalance(-1);
    }
    else{
      par->updateBalance(1);
    }
    if(par->getBalance()==0){
      //return;
      break;
      //did break so deost exist lop
    }
    else if(par->getBalance()==1){
      holder=par;
      par=par->getParent();
      //par->setBalance(0);
      //par->getParent()->setBalance(0);

    }
    else if(par->getBalance()==-1){
      holder=par;
      par=par->getParent();
      //par->setBalance(0);
      //par->getParent()->setBalance(0);
    }
    //right lot
    else if(par->getBalance()==-2){
      //mean moreleft
      if(par->getLeft()!=NULL&&par->getLeft()->getBalance()>0){
        leftR(par->getLeft());
        rightR(par);
        //add back here
        par->getParent()->setBalance(0);
        par->setBalance(0);
      }
      else if (par->getLeft()!=NULL&&par->getLeft()->getBalance()<=0){
        //leftR(par);
        rightR(par);
        if(par->getParent()->getLeft()!=NULL){
          par->getParent()->getLeft()->setBalance(0);
        }
        else if(par->getParent()->getRight()!=NULL){
          par->getParent()->getRight()->setBalance(0);
        }
        par->getParent()->setBalance(0);
      }
      //par->setBalance(0);
      //par->getParent()->setBalance(0);
      //must be lefts right since it was before i capture
      //par->getLeft()->getRight()->setBalance(0);
      //return;
      break;
    }
    //left lot
    else if (par->getBalance()==2){
      if(par->getRight()->getBalance()>=0){
        //remove getright cuz its zigzag
        leftR(par);
        par->getParent()->setBalance(0);
        par->setBalance(0);
      }
      else if (par->getRight()->getBalance()<0){
        //moved it to here
        rightR(par->getRight());
        leftR(par);
        //add for eleft
        if(par->getParent()->getLeft()!=NULL){
          par->getParent()->getLeft()->setBalance(0);
        }
        else if(par->getParent()->getRight()!=NULL){
          par->getParent()->getRight()->setBalance(0);
        }
        par->getParent()->setBalance(0);
      }
      //par->setBalance(0);
      //par->getParent()->setBalance(0);
      //must be rights left becasue it before i capture
      //par->getRight()->getLeft()->setBalance(0);
      //return;
      break;
    }

  }

}

template<class Key,class Value>
void AVLTree<Key,Value>::leftR(AVLNode<Key,Value>* holder){
  AVLNode<Key,Value>* par=holder->getParent();
  AVLNode<Key,Value>* r=holder->getRight();

  //check no null
  if(r==NULL){
    return;
  }
  AVLNode<Key,Value>* childL=nullptr;
  if(r!=NULL &&r->getLeft()){
    childL=r->getLeft();
  }
  // if(holder==root_){
  //hanging left subtee
  holder->setRight(childL);
  if(childL!=NULL){
    childL->setParent(holder);
  }
  if(par==NULL){
    this->root_=r;
    r->setParent(NULL);
    holder->setParent(r);
    r->setLeft(holder);

  }
  else{
    if(holder==par->getLeft()){
      par->setLeft(r);
      r->setParent(par);
    }
    else{
      par->setRight(r);
      r->setParent(par);
    }
    r->setLeft(holder);
    holder->setParent(r);
  }

}
template<class Key,class Value>
void AVLTree<Key,Value>::rightR(AVLNode<Key,Value>* holder){
  AVLNode<Key,Value>* par=holder->getParent();
  AVLNode<Key,Value>* r=holder->getLeft();
  //same but for right
  if(r==NULL){
    return;
  }
  AVLNode<Key,Value>* childR=nullptr;
  if(r!=NULL&&r->getRight()){
    childR=r->getRight();
  }
  holder->setLeft(childR);
  if(childR!=NULL){
    childR->setParent(holder);
  }
  if(par==NULL){
    this->root_=r;
    r->setParent(NULL);
    holder->setParent(r);
    r->setRight(holder);
  }
  else{
    if(holder==par->getRight()){
      par->setRight(r);
      r->setParent(par);
    }
    else{
      par->setLeft(r);
      r->setParent(par);
    }
    r->setRight(holder);
    holder->setParent(r);
  }
}

/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>:: remove(const Key& key)
{
    // TODO



  //   if(tempCur->getLeft()==cHolder2){
  //     dirVal=-1;
  //   }
  //   else{
  //     dirVal=1;
  //   }
  //   }
  //   delete temp;
  

}

template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


#endif
