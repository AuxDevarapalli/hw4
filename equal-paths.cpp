#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)

#endif

#include "equal-paths.h"
using namespace std;


// You may add any prototypes of helper functions here
/**
bool help(Node* root,int* futureDepth,bool* requirement){
  if (root==NULL){
    return true;
  }
  //section for if it is a leaf
  if(root->left==NULL&&root->right==NULL){
    depth=depthFinder(root,0);
    if(*requirement==false){
      requirement=true;
      *futureDepth=depth;
    }
    if(futureDepth!=depth){
      return false;
    }
  }
  bool left=help(root->left,futureDepth,requirement);
  bool right=help(root->right,futureDepth,requirement);
  if(left==true&&right==true){
    return true;
  }
  else{
    return false;
  }
  //if not, continue to recurse till it is leaf
    
  //help(root->next,de)
}
**/
int depthFinder(Node* root, int num){
  if(root->left==NULL&&root->right==NULL){
    return num;
  }
  if(root->left){
    return depthFinder(root->left,num+1);
  }
  else if (root->right){
    return depthFinder(root->right,num+1);
  }
}
bool checker(Node* root,int depth,int pemDepth){
  if(root==NULL){
    return true;
  }
  if(root->left==NULL && root->right==NULL){
    if(depth==pemDepth){
      return true;
    }
    else{
      return false;
    }
  }
  bool left=checker(root->left,depth+1,pemDepth);
  bool right=checker(root->right,depth+1,pemDepth);
  if(left==true&&right==true){
    return true;
  }
  else{
    return false;
  }
}

bool equalPaths(Node * root)
{
    // Add your code below
    if(root==NULL){
      return true;
    }
    int num=0;
    int pemDepth=depthFinder(root,num);
    bool answer=checker(root,0,pemDepth);
    return answer;



}

