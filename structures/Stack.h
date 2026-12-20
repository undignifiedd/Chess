  #pragma once
  #include "Node.h"
  #include <stdexcept>

  template <typename T>
  class Stack{
    Node<T> * top;

    public: 
    Stack(){
      top = nullptr;
    }
      Stack(const Stack&) = delete;
    Stack& operator=(const Sta  ck&) = delete;

    ~Stack(){
      while (!isEmpty()){
      pop();
      }
    }
    void push(T value){
      Node<T> *newNode = new Node<T>(value);
      newNode->next = top;
      top = newNode;
    }

    T pop(){
      if (isEmpty()){
      throw std::runtime_error("Stack is empty");
      }
      Node<T> *temp = top;
      top = top->next;
      T returning = temp->data;
      delete temp;
      return returning;
    }

    bool isEmpty(){
      return top==nullptr;
    }

    T peek(){
      if (top!=nullptr)
      return top->data;
      else
      throw std::runtime_error("Stack is empty");
    }
  };