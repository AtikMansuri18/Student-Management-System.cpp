//Full Code :- 
#include<iostream>
#include <string>
#include<fstream>
using namespace std;

class node
{
	public:	
		string name;//for student name
		int no;//for student roll number
		int sub;//for enter a Subject From user max=7
		double mark[7];//for student marks
		node*next;
		double total=0;//for marks Total
		double avg;//for Find Percentage of marks 
};

node* start=NULL;//for Starting poin .
node* top=NULL;//for Stack;

//push function for undo (fixed: now takes parameter)
void push(node* delnode)
{
	delnode->next = top;//link deleted node to stack
	top = delnode;//update top
}

//pop function for undo we use this beacuse of pop is return value and void is not giv return type
node* pop()
{
    if(top == NULL)
        return NULL;

    node* temp = top;
    top = top->next;
    temp->next = NULL;//disconnect from stack

    return temp;
}

void add()
{
	node* newnode=new node();
	newnode->total=0;

	cout<<"Enter Student Name :-  ";
	cin>>newnode->name;

	cout<<"Enter a Roll-Number :- ";
	cin>>newnode->no;

	//duplicate check
	node* ptr = start;
	while(ptr != NULL)
	{
	    if(ptr->no == newnode->no)
	    {
	        cout<<"Duplicate Roll No!\n";
	        delete newnode;
	        return;
	    }
	    ptr = ptr->next;
	}
		
	cout<<"Enter Total Subjects (max 7) :-  \n";
	cin>>newnode->sub;

	if (newnode->sub > 7 || newnode->sub <= 0)
	{
		cout<<"Invalid Subject Count :- \n";
		delete newnode;	
		return;
	}

	cout<<"Enter a Subject-Mark :- \n";	

	for (int i = 0; i < newnode->sub; ++i)
	{
		while(true)
		{		
			cout<<"Subject "<<i+1<<":- ";
			cin>>newnode->mark[i];

			if(newnode->mark[i] >= 0 && newnode->mark[i] <= 100)
			{
				newnode->total +=newnode->mark[i];
				break;
			}
			else
			{
				cout<<"Enter Valid Marks (0-100 only)\n";
			}
		}	
	}	

	newnode->avg=newnode->total/newnode->sub;
	newnode->next=NULL;

	if (start==NULL)
	{
		start=newnode;
	}
	else
	{
		node *ptr;
		ptr=start;
		while(ptr->next != NULL)
		{
			ptr=ptr->next;
		}	
		ptr->next=newnode;
	}
}

//Display The Student Details
void display()
{
	node *ptr=start;

	cout<<"\n-------Student List--------- \n";

	while(ptr != NULL)
	{
		cout<<"\nName    :- "<<ptr->name;
		cout<<"\nRoll-No :- "<<ptr->no;
		cout<<"\nMarks   :- ";

		for (int i = 0; i < ptr->sub; ++i)
		{
			cout<<ptr->mark[i]<<" ";
		}

		cout<<endl;
		cout<<"Total is  :- "<<ptr->total<<"/"<<(ptr->sub * 100)<<endl;
		cout<<"Percentage is :- "<<ptr->avg<<"%\n";

		ptr=ptr->next;
	} 
}

//Delete
void deletee()
{
	if (start == NULL)
	{
		cout<<"List is Empty : -\n ";
		return;
	}

	int r;
	cout<<"Enter a Delete Roll-Number :-  ";
	cin>>r;

	node *ptr=start;
	node *prev=NULL;
	
	while(ptr != NULL && ptr->no != r)	
	{
		prev=ptr;
		ptr=ptr->next;
	}	

	if (ptr==NULL)
	{
		cout<<"Student is Not Found :- ";
		return;
	}

	if (ptr==start)
	{
		start = ptr->next;
	}
	else
	{
		prev->next = ptr->next;
	}	

	//fixed: do not delete, push into stack for undo
	ptr->next=NULL;
	push(ptr);

	cout<<"Student Deleted Successfully!\n";
}

//Update Student Details
void update()
{
	if (start==NULL)
	{
		cout<<"List is Empty :- \n";
		return;
	}	

	int r;
	cout<<"Enter a Update Roll-Number :-  ";
	cin>>r;

	node *ptr=start;

	//fixed: correct traversal condition
	while(ptr != NULL && ptr->no != r) 
	{
		ptr=ptr->next;
	}

	if(ptr == NULL)
    {
        cout<<"Student Not Found!\n";
        return;
    }

    cout<<"\n--- Update Student ---\n";

    cout<<"Enter New Name :- ";
    cin>>ptr->name;

    cout<<"Enter Total Subjects (max 7) :- ";
    cin>>ptr->sub;

    if(ptr->sub > 7 || ptr->sub <= 0)
    {
        cout<<"Invalid Subject Count!\n";
        return;
    }

    ptr->total = 0;

    for(int i = 0; i < ptr->sub; i++)
    {
        while(true)
        {
            cout<<"Subject "<<i+1<<":- ";
            cin>>ptr->mark[i];

            if(ptr->mark[i] >= 0 && ptr->mark[i] <= 100)
            {
                ptr->total += ptr->mark[i];
                break;
            }
            else
            {
                cout<<"Enter Valid Marks (0-100 only)\n";
            }
        }
    }

    ptr->avg = ptr->total / ptr->sub;

    cout<<"Student Updated Successfully!\n";
}

//Undo Student From Delete Student Use Stack
void undo()
{
	node* restore=pop();

	if(restore == NULL)
    {
        cout<<"Nothing to Undo!\n";
        return;
    }

    if (start == NULL)
    {
    	start = restore;
    }
    else
    {
    	node *ptr=start;
    	while(ptr->next != NULL)
        {
            ptr = ptr->next;
        }
        ptr->next = restore;
    }

    cout<<"Undo Successful! Student Restored.\n";	
}


//SearchStudent 
void searchStudent()
{
	if (start == NULL)
	{
		cout<<"List is Empty :- \n";
		return;
	}
	int r;
	cout<<"Enter a Search Roll-Number :- ";
	cin>>r;

	node *ptr=start;

	while(ptr != NULL)
	{
		if (ptr->no == r)
		{
			cout<<"\nStudent Found!\n";

			cout<<"Name    :- "<<ptr->name<<endl;
			cout<<"Roll-No :- "<<ptr->no<<endl;

			cout<<"Marks   :- ";
			for (int i = 0; i < ptr->sub; ++i)
			{
				cout<<ptr->mark[i]<<" ";
			}
			cout<<endl;

			cout<<"Total is  :- "<<ptr->total<<"/"<<(ptr->sub * 100)<<endl;
			cout<<"Percentage is :- "<<ptr->avg<<"%\n";

			return;//stop after found
		}
		ptr=ptr->next;
	}	

	cout<<"Student Not Found!\n";
}

//Short Student

void shorting()
{
	if (start == NULL)
	{
		cout<<"List is Empty \n";
		return;
	}

	node *i,*j;//for the For Loop.

	for (i = start; i -> next != NULL ; i = i->next)
	{
		for (j = i->next ; j  != NULL ; j = j->next)
		{
			if (i->total < j->total)
			{
				//Swap data In shorting Max Maraks 
				swap(i->name, j->name);
				swap(i->no, j->no);
				swap(i->sub, j->sub);
				swap(i->total, j->total);
				swap(i->avg, j->avg);
				for(int k = 0; k < 7; k++)
				{
					swap(i->mark[k], j->mark[k]);
				}
			}
		}
	}

	cout<<"Students Sorted by Marks (Highest First)\n";
	display();//disply shorting by marks
}


//Save the Data to Txt file

void savefile()
{
	ofstream file("StudentData.txt");//save file 

	if (!file)
	{
		cout<<"File Erorr! \n";
		return;
	}

	node*ptr=start;

	while(ptr != NULL)
	{
		file<<"Student Name 	   :- "<<ptr->name<<"\n";
		file<<"Student Roll-Number :- "<<ptr->no<<"\n";
		file<<"Student Subjects    :- "<<ptr->sub<<"\n";

		file<<"Marks :- ";
		for (int i = 0; i < ptr->sub; ++i)
		{
			file<<ptr->mark[i]<<" ";		
		}	
		file<<endl; 

		file<<"Total   :- "<<ptr->total<<"\n",
		file<<"Average :- "<<ptr->avg<<"\n";

		file<<"----------------------"<<endl;

		ptr=ptr->next;	
	}

	file.close();

	cout<<"Data Saved Successfully :- \n";

} 

//Load File Return Load Data For Txt file
void loadfile()
{
	ifstream file("StudentData.txt");
	
	if (!file)
	{
		cout<<"File Not Found ! \n";
		return;
	}

	start=NULL;//reset list

	node* rear=NULL;//Decalre rear 

	string line;//to store data in this

	while(true)
    {
        node* newnode = new node();
        newnode->total = 0;

        // Name line
        if(!getline(file, line)) break;
        if(line == "") continue;

        newnode->name = line.substr(line.find(":-") + 3);

        // Roll
        getline(file, line);
        newnode->no = stoi(line.substr(line.find(":-") + 3));

        // Subjects
        getline(file, line);
        newnode->sub = stoi(line.substr(line.find(":-") + 3));

        // Marks
        getline(file, line);
        string marksLine = line.substr(line.find(":-") + 3);

        int x = 0;//convert string to int
        string temp = "";//marks store here

        for(int i = 0; i <= marksLine.length(); i++)
        {
            if(i == marksLine.length() || marksLine[i] == ' ')
            {
                if(temp != "")
                {
                    newnode->mark[x++] = stod(temp);
                    temp = "";
                }
            }
            else
            {
                temp += marksLine[i];
            }
        }

        // Total
        getline(file, line);
        newnode->total = stod(line.substr(line.find(":-") + 3));//stod=covert string to double

        // Average
        getline(file, line);
        newnode->avg = stod(line.substr(line.find(":-") + 3));

        // skip separator line
        getline(file, line);

        newnode->next = NULL;

        if(start == NULL)
        {
            start = newnode;
            rear = newnode;
        }
        else
        {
            rear->next = newnode;
            rear = newnode;
        }
    }

	
	file.close();

	cout<<"Data Loaded Successfully!\n";

}

int main()
{
	int c;

	do
	{
		cout<<"\n1. Add Student";
		cout<<"\n2. Display";
		cout<<"\n3. Delete";
		cout<<"\n4. Update";
		cout<<"\n5. Undo";
		cout<<"\n6. SearchStudent";
		cout<<"\n7. Short By Marks";
		cout<<"\n8. Save File";
		cout<<"\n9. Load File";	
		cout<<"\n10.Exit";
		cout<<"\nEnter choice: \n";
		cin>>c;

		switch(c)
		{
			case 1: add(); break;
			case 2: display(); break;
			case 3: deletee(); break;
			case 4: update(); break;
			case 5: undo(); break;
			case 6: searchStudent(); break;
			case 7: shorting(); break;
			case 8: savefile(); break;	
			case 9: loadfile(); break;
			case 10: break;		
		}

	}while(c != 10);
}
