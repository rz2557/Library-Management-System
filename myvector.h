//============================================================================
// Name         : myvector.h
// Author       : Rishan Zeru
// Version      : 1.0
// Date Created : 06/04/2024
// Date Modified:
// Description  : Vector implementation in C++
//============================================================================
#ifndef MYVECTOR_H
#define MYVECTOR_H
#include<iostream>
#include<cstdlib>
#include<iomanip>
#include <stdexcept>
#include<sstream>

using namespace std;
template <typename T>
class MyVector
{
	private:
		T *data;						//pointer to int(array) to store elements
		int v_size;						//current size of vector (number of elements in vector)
		int v_capacity;					//capacity of vector
	public:
		MyVector();						//No argument constructor
		MyVector(int cap);				//One Argument Constructor
		MyVector(const MyVector& other);		//Copy Constructor
		~MyVector();					//Destructor
		void push_back(T element);		//Add an element at the end of vector
		void insert(int index, T element); //Add an element at the index 
		void erase(int index);			//Removes an element from the index
		T& operator[](int index);		//return reference of the element at index
		T& at(int index); 				//return reference of the element at index
		const T& front();				//Returns reference of the first element in the vector
		const T& back();				//Returns reference of the Last element in the vector
		int size() const;				//Return current size of vector
		int capacity() const;			//Return capacity of vector
		bool empty() const; 			//Return true if the vector is empty, False otherwise
		void shrink_to_fit();			//Reduce vector capacity to fit its size
};


class VectorEmpty : public exception
{
public:
    // Override the 'what' method from the base class 'exception'
    virtual const char* what() const throw()
    {
        // Return a message indicating that the vector is empty
        return "The vector is empty";
    }
};


//========================================
template <typename T>
MyVector<T>::MyVector()
{
    this->data = NULL;
    
    this->v_size = 0;
    
    this->v_capacity = 0;
    
}
//========================================
template <typename T>
MyVector<T>::MyVector(int cap)
{
    this->v_size = 0;
    
    this->v_capacity = cap;
    
    this->data = new T [v_capacity];
    
}
//========================================
template <typename T>
MyVector<T>::MyVector(const MyVector &other)
{
    this->v_capacity = other.v_capacity;
    
    this->data = new T [v_capacity];
    
    for(int i=0; i<v_capacity; i++)
        this->data[i] = other.data[i];
    
    this->v_size = other.v_size;
    
}

//========================================
template <typename T>
MyVector<T>::~MyVector()
{
    delete [] data;
}

//========================================
template <typename T>
int MyVector<T>::size() const
{
    // Return the current size of the vector
    return v_size;
}


//========================================
template <typename T>
int MyVector<T>::capacity() const
{
    // Return the capacity of the vector
    return v_capacity;
}
//========================================
template <typename T>
bool MyVector<T>::empty() const
{
    // Check if the vector is empty
    if (v_size == 0)
    {
        return true;
    }
    return false;
}
//========================================
template <typename T>
void MyVector<T>::push_back(T element)
{

    // Check if the vector is full
    if (v_size == v_capacity)
    {
        // Double the capacity if the vector is full
        if (v_capacity == 0)
        {
            data = new T [1];
            data[0] = element;
            v_size++;
            v_capacity++;
        }
        else
        {
            T* array;
            array = new T[2 * v_capacity];
            // Copy existing elements to the new array
            for (int i = 0; i < v_capacity; i++)
            {
                array[i] = data[i];
            }
            // Delete the old data array
            delete[] data;
            // Update data pointer to point to the new array
            data = array;
            // Update capacity to twice the previous value
            v_capacity = 2 * v_capacity;
            // Insert the new element
            data[v_size] = element;
            // Increment the size
            v_size++;
        }
    }
    else
    {
        // Insert the new element at the end of the vector
        data[v_size] = element;
        // Increment the size
        v_size++;
    }
}
//===============================================================================
template <typename T>	
void MyVector<T>::insert(int index,T element)
{
    // Check if the index is out of range
    if (index < 0 || index > v_size-1)
    {
        throw out_of_range("Index out of range");
    }

    // Check if the vector needs to be resized
    if (v_size == v_capacity)
    {
        T* array = new T[2 * v_capacity];
        // Copy elements before the insertion point
        for (int i = 0; i < index; i++)
        {
            array[i] = data[i];
        }
        // Insert the new element
        array[index] = element;
        // Copy elements after the insertion point
        for (int i = index; i < v_size; i++)
        {
            array[i + 1] = data[i];
        }
        // Delete the old data array
        delete[] data;
        // Update data pointer to point to the new array
        data = array;
        // Update capacity to twice the previous value
        v_capacity *= 2;
    }
    else
    {
        // Shift elements to the right to make space for the new element
        for (int i = v_size; i > index; i--)
        {
            data[i] = data[i - 1];
        }
        // Insert the new element
        data[index] = element;
    }

    // Increment the size
    v_size++;

		
}
//================================================================================
template <typename T>	
void MyVector<T>::erase(int index)
{
    // Check if the index is out of range
    if (index < 0 || index > v_size - 1 )
    {
        throw out_of_range("Index out of range");
    }
    
    else
    {

    // Shift elements to the left to overwrite the element to be erased
    for (int i = index; i < v_size - 1; i++)
    {
        data[i] = data[i + 1];
    }

    // Decrement the size
    v_size--;
    }
}
//==================================================================================
template <typename T>
T& MyVector<T>::operator[](int index)
{
    // Return a reference to the element at the specified index
    return data[index];
}
//========================================
template <typename T>
T& MyVector<T>::at(int index)
{
    // Check if the index is out of range
    if (index < 0 || index > v_size-1)
    {
        throw out_of_range("Index out of range");
    }
    else
    {

    // Return a reference to the element at the specified index
    return data[index];
    }
}
//========================================
template <typename T>
const T& MyVector<T>::front()
{
    // Check if the vector is empty
    if (empty())
    {
        // Throw an exception indicating that the vector is empty
        throw VectorEmpty();
    }
    else
    {
        // Return a reference to the first element of the vector
        return data[0];
    }
}
//========================================
template <typename T>
const T& MyVector<T>::back()
{
    // Check if the vector is empty
    if (empty())
    {
        // Throw an exception indicating that the vector is empty
        throw VectorEmpty();
    }
    else
    {
        // Return a reference to the last element of the vector
        return data[v_size - 1];
    }
}
//======================================
template <typename T>
void MyVector<T>::shrink_to_fit()		//Reduce vector capacity to fit its size.
{
    // Check if the vector has unused capacity
    if (v_size < v_capacity)
    {
        // Create a new array with the size equal to the current size of the vector
        T* array = new T[v_size];
        // Copy elements from the old array to the new array
        for (int i = 0; i < v_size; i++)
        {
            array[i] = data[i];
        }
        // Delete the old data array
        delete[] data;
        // Update data pointer to point to the new array
        data = array;
        // Update capacity to match the size
        v_capacity = v_size;
    }
}
#endif
