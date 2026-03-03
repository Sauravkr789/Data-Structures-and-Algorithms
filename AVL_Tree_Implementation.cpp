#include <bits/stdc++.h>
using namespace std;

class Node
{
 public:
 	int value, height;
 	Node* left, *right;
 	
 	Node(int _value)
 	{
 		value=_value;
 		height=1;
 		left=right=NULL;
 	}
};

void Inorder(Node* root)
{
	if(!root) return;
	
	Inorder(root->left);
	cout<<root->value<<" ";
	Inorder(root->right);
}

int getHeight(Node* root)
{
	if(!root) return 0;
	
	return root->height;
}

int isBalance(Node* root)
{
	return getHeight(root->left)-getHeight(root->right);
}

// L L case
Node* rightRotation(Node* root)
{
	Node* child=root->left;
	Node* childRight=child->right;
	
	child->right=root;
	root->left=childRight;
	
	//Update the height
	root->height=1+max(getHeight(root->left),getHeight(root->right));
	child->height=1+max(getHeight(child->left),getHeight(child->right));
	
	return child;
}

// R R case
Node* leftRotation(Node* root)
{
	Node* child=root->right;
	Node* childLeft=child->left;
	
	child->left=root;
	root->right=childLeft;
	
	//Update the height
	root->height=1+max(getHeight(root->left),getHeight(root->right));
	child->height=1+max(getHeight(child->left),getHeight(child->right));
	
	return child;
}

Node* insertNode(Node* root, int key)
{
	//Root doesn't exist
	if(!root) return new Node(key);
	
	//Already tree is there
	if(key<root->value)
	{
		root->left=insertNode(root->left,key);
	}
	else if(key>root->value)
	{
		root->right=insertNode(root->right,key);
	}
	else 
	{
		return root;
	}
	
	//Update height
	root->height=1+max(getHeight(root->left),getHeight(root->right));
	
	//Check for balance
	int balance=isBalance(root);
	
	//5 cases
	//Left Left case
	if(balance>1 && key<root->left->value)
	{
		return rightRotation(root); //Right rotation of top element
	}
	//Right Right case
	else if(balance < -1  && root->right->value<key)
	{
		return leftRotation(root); //Left rotation of top element
	}
	//Left Right case
	else if(balance>1 && root->left->value<key)
	{
		root->left=leftRotation(root->left);
		return rightRotation(root);
	}
	//Right Left case
	else if(balance < -1 && root->right->value>key)
	{
		root->right=rightRotation(root->right);
		return leftRotation(root);
	}
	//No change
	else
	{
		return root;
	}
}

Node* deleteNode(Node* root, int key)
{
	if(!root) return NULL;
	
	if(key<root->value) root->left=deleteNode(root->left,key);
	else if(key>root->value) root->right=deleteNode(root->right,key);
	else
	{
		//leaf node
		if(root->left==NULL && root->right==NULL)
		{
			delete root;
			return NULL;
		}
		//only left or right exist
		else if(root->right==NULL && root->left)
		{
			Node* temp=root->left;
			delete root;
			return temp;
		}
		else if(root->left==NULL && root->right)
		{
			Node* temp=root->right;
			delete root;
			return temp;
		}
		//Both left and right exist
		else
		{
			Node* curr=root->left;
			while(curr->right)
			{
				curr=curr->right;
			}
			
			root->value=curr->value;
			root->left=deleteNode(root->left,curr->value);
		}
	}
	
	//Update height
	root->height=1+max(getHeight(root->left),getHeight(root->right));
	
	//Check for balance
	int balance=isBalance(root);
	
	if(balance>1) //left side
	{
		if(isBalance(root->left)>=0) //LL
		{
			return rightRotation(root);
		}
		else //LR
		{
			root->left=leftRotation(root->left);
			return rightRotation(root);
		}
	}
	else if(balance<-1) //right side
	{
		if(isBalance(root->right)<=0)//RL
		{
			return leftRotation(root);
		}
		else//RR
		{
			root->right=rightRotation(root->right);
			return leftRotation(root);
		}
	}
	else 
	{
		return root;
	}
}

int32_t main()
{
  Node* root=NULL;
  
  root=insertNode(root,10);
  root=insertNode(root,30);
  root=insertNode(root,100);
  root=insertNode(root,15);
  root=insertNode(root,80);
  root=insertNode(root,90);
  root=insertNode(root,110);
  root=insertNode(root,5);
  
  Inorder(root);
  
  root=deleteNode(root,80);
  cout<<endl;
  Inorder(root);
  return 0;
}

