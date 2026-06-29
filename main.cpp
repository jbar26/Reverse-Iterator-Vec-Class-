#include <iostream>

using namespace std;

class vec
{
private:
	int* arr;
	int arr_size;
	int arr_capacity;

public:
	vec()
	{
		arr = nullptr;
		arr_size = 0;
		arr_capacity = 0;
	}

	vec(int size)
	{
		if (size == 0)
		{
			arr = nullptr;
		}
		else
		{
			arr = new int[size];   // new - asking for memory on the heap
		}
		arr_size = size;
		arr_capacity = size;

	}
	~vec()
	{
		delete[] arr;        // give memory back to the heap

	}
	int size()
	{
		return arr_size;
	}
	int capacity()
	{
		return arr_capacity;
	}
	
	void push_back(int x) {
		// case 1: we have the capacity to add x at end.
		if (arr_size < arr_capacity) {
			arr[arr_size] = x;
			arr_size++;
		}
		// case 2: we need to resize and case 3 empty vector and reize
		else {
			if (arr_capacity == 0) {
				arr_capacity = 1;
			}
			else {
				arr_capacity *= 2;
			}
			int* new_arr = new int[arr_capacity];  // new location in heap twice the size

			for (int i = 0; i < arr_size; i++) {  // copy values over
				new_arr[i] = arr[i];
			}

			new_arr[arr_size] = x;    // add x to last position

			delete[] arr;             // delete old arr pointer AND the elements freeing up space
			arr = new_arr;            // have arr now point to the new array
			arr_size++;				// update size 

			cout << "Array resized to " << arr_capacity << endl;
		}
		cout << "Pushed back " << x << endl;
	}

	int pop_back()  // return the element that was removed.  Could change capacity if size is less than half capacity
	{
		if (arr_size == 0) {
			cout << "Error: size 0" << endl;
			return -1;
		}
		arr_size--;
		return arr[arr_size];

	}


	int& at(int index)  // returns reference (instead of pointer) User gets ref so can change the vec if wants to
	{
		return (arr[index]);
	}

	int& operator[](int index)  // operator overload for [ ] but same function as above
	{
		return arr[index];
	}


	//create Iterator class in public part of Vector so can use freely in main.
	class reverse_iterator
	{
	private:
		int* rptr;

	public:
		reverse_iterator(int* p)
		{
			rptr = p;
		}
		bool operator==(reverse_iterator other)
		{
			return rptr == other.rptr;
		}
		bool operator!=(reverse_iterator other)
		{
			return rptr != other.rptr;
		}
		int& operator*()
		{
			return *rptr;
		}
		reverse_iterator operator+ (int x)
		{
			return reverse_iterator(rptr - x);
		}
		reverse_iterator operator- (int x)
		{
			return reverse_iterator(rptr + x);
		}
		reverse_iterator operator++ ()   //post-fix version
		{
			return reverse_iterator(rptr--);  
		}
		reverse_iterator operator++ (int)  // pre-fix version
		{
			return reverse_iterator(rptr--);
		}
		reverse_iterator operator-- ()    //post-fix version
		{
			return reverse_iterator(rptr++);  
		}
		reverse_iterator operator-- (int)    //pre-fix version
		{
			return reverse_iterator(rptr++);
		}
		int& operator[] (int index)
		{
			return *(rptr - index);
		}

	};
	class iterator
	{
	private:
		int* ptr;

	public:
		iterator(int* p)  // constructor to set values
		{
			ptr = p;
		}
		bool operator==(iterator other)
		{
			return ptr == other.ptr;
		}
		bool operator!=(iterator other)
		{
			return ptr != other.ptr;
		}
		//dereference operator - returns the reference to the int so can change the value.  (not a copy of the value)
		int& operator*()  //uniary operator - only one operand so don't need anything for our arguement
		{
			return *ptr;
		}
		iterator operator++()
		{
			return iterator(ptr++);
		}
		iterator operator++(int)   // prefix version
		{
			return iterator(ptr++);	  // we will just implement the same as postfix. No reason to make it behave differently.
		}
		iterator operator+(int num)
		{
			 return iterator(ptr + num);
		}
		iterator operator+=(int num)    
		{
			return iterator(ptr += num);
		}
		int& operator[] (int index)
		{
			return *(ptr + index);
		}
	};
	
	iterator begin()   // in the vector class - not iterator class.
	{
		return iterator(arr);  // constructs an iterator with an int* int pointer that is the same as the start of our array.
	}
	iterator end()
	{
		return iterator(arr + arr_size);  // returns iterator at one past end of array
	}
	reverse_iterator rbegin()
	{
		return reverse_iterator(arr + arr_size - 1);
	}
	reverse_iterator rend()
	{
		return reverse_iterator(arr - 1);
	}
};



int main()
{
	vec v1 = vec(0);

	// or can ask at runtime how many elements we want to store
	/*int y;
	cout << "What size do you want your vec v2 to be? " << endl;
	cin >> y;
	vec v2 = vec(y);*/
	// int arr[y];  // This does not work bec array needs a constant here and not y.  So array size must be determined at compile time.

	// where as regular arrays require the size to be known at compile time, we can use dynamic memory allocation to create arrays of variable size at runtime.
	// so int arr[y]; is not valid in C++ because the size of the array must be a compile-time constant, but we can use dynamic memory allocation to create an array of size y at runtime.


	for (int i = 0; i < v1.size(); i++)  // populating
	{
		// v1[i] = i;  we want to essentually do this but with our vec class.  have to overload [ ] 
		// v1.at(i) = i;
		v1[i] = i;			// [] has been overloaded now
	}
		
	//for (int i = 0; i < v1.size(); i++)  // printing
	//{
	//	//cout << v1.at(i) << endl;
	//	cout << v1[i] << endl;
	//}

	//cout << "vector 3" << endl;
	vec v3 = vec();
	
	
	/*for (int i = 0; i < 100; i++)
	{
		 v3.push_back(i);
	}*/
	// below doesn't work bec size constantly changing. Instead of using an upper bound, use a lower bound with while loop
	/*for (int i = 0; i < v3.size(); i++) {
		cout << v3.pop_back() << endl;
	}*/

	// Do this instead
	/*while (v3.size() > 0)
	{
		cout << v3.pop_back() << endl;
	}*/


	// Iterators!  Week 4 Video 3.  
	// want to traverse through our vector in this class
	// code for the for-each loop
	cout << "\n\n" << endl;
	vec v4 = vec(100);

	for (int i = 0; i < 100; i++)
	{
		v4[i] = i;
	}
	/*for (int i = 0; i < 100; i++)
	{
		cout << v4[i] << endl;
	}*/

	/*for (int x : v4)
	{
		cout << "for each works: " << x << endl;
	}*/
	//vec::iterator start = v4.begin();
	//vec::iterator end = v4.end();
	//start = start + 5;		// can also do + and += because we overloaded those operators
	//start += 5;  
	//	while (start != end)
	//
	// {
	//	cout << *start << endl;
	//	start++;
	//}
		vec::reverse_iterator rstart = v4.rbegin();
		vec::reverse_iterator rend = v4.rend();
		
		while (rstart != rend)
		{
			cout << *rstart << endl;
			rstart++;
		}

	//for (int x : v4)  // this version of for each can NOT change the value of x
	//{
	//	x = 123;
	//	cout << x << endl;  // vals appear to change, but change not held outside loop
	//}
	//for (int x : v4)  // values unchanged
	//{
	//	cout << x << endl;
	//}
	//for (int& x : v4)  // this version of for each can change the value of x
	//{
	//	x = 123;
	//	cout << x << endl;
	//}


}