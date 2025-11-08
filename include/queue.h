#pragma once

#include "list.h"

namespace DATA_STRUCTURE {

template<class data_base>
class queue : public list<data_base> {
    public:
        queue() = default;
        ~queue() = default;

        bool empty() override {
            // TODO
            if (top_index != tail_index) return false;
            return true;
        }
        void pop() override {
            if (!empty())
                top_index = (top_index + 1) % MAX_LINK_LIST_NUM;
        }
        data_base top() override {
            // TODO
            if (!empty()) return list_data[top_index];
            data_base tmp;
            return tmp;
        }
        void push(data_base push_data) override {
            int next_tail = (tail_index + 1) % MAX_LINK_LIST_NUM;
            if (next_tail != top_index) {
                list_data[tail_index] = push_data;
                tail_index = next_tail;
            }
        }
        void clear() override {
            top_index = 0;
            tail_index = 0;
        }
    private:
        int top_index = 0;
        int tail_index = 0;
        data_base list_data[MAX_LINK_LIST_NUM];
};

}
