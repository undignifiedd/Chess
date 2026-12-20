#pragma once

  template <typename T>
  struct DoubleNode{
   T data;
   DoubleNode * next;
   DoubleNode * prev;

   DoubleNode(T value){
    data = value;
    next = nullptr;
    prev = nullptr;
   }
};