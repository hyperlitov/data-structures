#include <iostream>
#include <array>
#define N 5
struct My_vecor


{
	int *arr;
	int size = 0;
	int capacity = N;
	My_vecor(int my_size, int value = 0)
    {
		std::cout << "Constructor has been called" << std::endl;
        if (my_size > capacity) 
		{
			arr = new int[my_size];
			size = my_size;
			
			capacity = my_size;
		}
		else 
		{
			arr = new int[capacity];
			size = my_size;
		}
		for (int i = 0; i < my_size; i++) arr[i] = value;
		size = my_size;
    }

	void resize(int resize, int value = 0)
    {
		if (resize > capacity)
		{
			int *newarr = new int[resize];
			for (int i = 0; i < size; i++) newarr[i] = arr[i];
			for (int i = size; i < resize; i++) newarr[i] = value;
			delete [] arr;
			arr = newarr;
			size = resize;
			capacity = resize;
		}
		else{
			for (int i = size; i < resize; i++) arr[i] = value;
			size = resize;
		}
    }
	void push_back(int value){
		if (size == capacity){
			int old_size = size;
			resize(capacity + N,0);
			arr[old_size] = value;
			size = ++old_size;
		}
		else if(size < capacity){
			arr[size] = value;
			size++;
		}
	}

	void emplace(int pos, int value)
	{
	  if (pos >= 0 && pos <= size)
	  {
		if (pos == size)
		{
		  return push_back(value);
		}
		else
		{
		  if (size == capacity)
		  {
			capacity++;
		  }
		  size++;
		  int* newarr = new int[size];
		  for(int i = 0; i < pos; ++i) newarr[i] = arr[i];
		  newarr[pos] = value;
		  for(int i = pos + 1; i < size; ++i) newarr[i] = arr[i];
		  delete []arr;
		  arr = newarr;
		}
	  }
	}
void insert(int pos, int n, int value)
	{
	  if (pos >= 0 && pos <= size)
	  {
		  if (size + n > capacity)
		  {
			capacity = size + n - capacity;
		  }
		  size+=n;
		  int* newarr = new int[size];
		  for(int i = 0; i < pos; ++i) newarr[i] = arr[i];
		  for (int i = pos; i < pos + n; i++) newarr[i] = value;
		  for(int i = pos + n; i < size; ++i) newarr[i] = arr[i - n];
		  delete []arr;
		  arr = newarr;
		}
	}
void insert(int pos, int begin, int end, int *arr1)
{
	if (pos >= 0 && pos <= size)
	  {
		  if (size + end - begin + 1 > capacity)
		  {
			capacity = size + end - begin + 1 - capacity;
		  }
		  size += end - begin + 1;
		  int* newarr = new int[size];
		  for(int i = 0; i < pos; ++i) newarr[i] = arr[i];
		  for (int i = pos; i < pos + end - begin + 1; i++)
		  {
			for (int j = begin; j <= end; j++) newarr[i] = arr1[j];
		  }
		  for(int i = pos + end - begin + 1; i < size; ++i) newarr[i] = arr[i - (end - begin + 1)];
		  delete []arr;
		  arr = newarr;
		}
}

void insert(int pos, My_vecor values)
{
	if (pos >= 0 && pos <= size)
	  {
		  if (size + values.size > capacity)
		  {
			capacity = size + values.size;
		  }
		  size += values.size;
		  int* newarr = new int[size];
		  for(int i = 0; i < pos; ++i) newarr[i] = arr[i];
		  for (int i = 0; i < values.size; i++)
		  {
			newarr[pos + i] = values[i];
		  }
		  for(int i = pos + values.size; i < size; ++i) newarr[i] = arr[i - (values.size)];
		  delete []arr;
		  arr = newarr;
		}
}

    void clear()
    {
        size = 0;
    }

    int erase(int p)
    {
        if (p >= 0 && p <= size)
        {
            int *newarr = new int[size-1];
			capacity = size-1;
            for (int i = 0; i < p; i++)
            {
                newarr[i] = arr[i];
            }
			for(int i = p; i < size - 1; i++){
				newarr[i] = arr[i+1];
			}
			delete [] arr;
			arr = newarr;
            size--;
            return p;
        }
    }

    int erase(int begin, int end)
    {
        if (begin >= 0 && end <= size)
        {
            if(end == size - 1)
            {
                size = begin;
                return begin - 1;
            }
            int *newarr = new int[size - end + begin - 1];
            for (int i = 0; i < begin; i++) newarr[i] = arr[i];
            for (int i = end + 1; i < size; i++) 
            {
                newarr[begin] = arr[i];
                begin++;
            }
            delete []arr;
            size = begin + 1;
            return end + 1;
        }
    }
    bool empty()
    const{
        return size == 0;
    }
	void pop_back(){
		if (size > 0){
			size--;
		}
		if (size < capacity - N){
			int *newarr = new int[size];
			for (int i = 0; i < size; i++) newarr[i] = arr[i];
			delete [] arr;
			arr = newarr;
			capacity = size;
		}
	}
	int operator[](int i){
		return arr[i];
	}
	int at(int i){
		return arr[i];
	}
	int front(){
		return arr[0];
	}
	int back(){
		return arr[size-1];
	}

	void change(int i, int value){
		arr[i] = value;
	}
	void print(){
		for (int i = 0; i < size; i++){
			std::cout << arr[i] << ' ';
		}
		std::cout << std::endl;
		
	}
	bool is_here(int value){
		
		for(int i = 0; i < size; ++i){
			if(arr[i] == value){
				return 1;
			}
		}
		return 0;
		
	}
	~My_vecor()
    {
		std::cout << "Destructor has been called" << std::endl;
        delete[] arr;
        arr = nullptr;
    }

};

My_vecor uni(My_vecor list1, My_vecor list2){
	My_vecor new_list(0);
	int counter = 0;
	for(int i = 0; i < list2.size; ++i){
		if(!new_list.is_here(list2.at(i))){
			new_list.push_back(list2.at(i));
		}
	}
	for(int i = 0; i < list1.size; ++i){
		if(!new_list.is_here(list1.at(i))){
			new_list.push_back(list1.at(i));
		}	
	}
	return new_list;
}

int main(){
	My_vecor new_list1(0);
	new_list1.push_back(1);
	new_list1.push_back(3);
	new_list1.push_back(5);
	new_list1.push_back(7);
	new_list1.print();
	My_vecor new_list2(0);
	new_list2.push_back(2);
	new_list2.push_back(4);
	new_list2.push_back(5);
	new_list2.push_back(7);
	new_list2.print();
	
	uni(new_list1, new_list2).print();
	return 0; 	
}