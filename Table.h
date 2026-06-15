#pragma once
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>

template <typename T>
class Table {

private:
    std::vector<T> data = std::vector<T>();
    std::size_t $size = 0;
    std::unordered_set<int> mem_del;
    int del_count = 0;

    /// 逻辑下标 → 物理下标：跳过 mem_del 中已软删除的项
    int physicalIndex(const int logical) const {
        int seen = 0;
        for (std::size_t p = 0; p < data.size(); ++p) {
            if (mem_del.contains(static_cast<int>(p))) continue;
            if (seen == logical) return static_cast<int>(p);
            ++seen;
        }
        return -1;   // 越界
    }

public:
    void add(T item) {
        data.push_back(item);
        $size++;
    }

    /// 按逻辑下标软删除
    void del(const int index) {
        const int p = physicalIndex(index);
        if (p < 0) return;
        if (mem_del.insert(p).second) ++del_count;
    }

    /// 按逻辑下标编辑
    void edit(const int index, T item) {
        const int p = physicalIndex(index);
        if (p < 0) return;
        data[p] = std::move(item);
    }

    void clear() {
        data.clear();
        mem_del.clear();
        $size = 0;
        del_count = 0;
    }

    std::size_t size() const {
        return $size - del_count;
    }

    /// 按逻辑下标访问，自动跳过已删除项
    T& operator[](const size_t index) {
        return data[physicalIndex(index)];
    }

    const T& operator[](const size_t index) const {
        return data[physicalIndex(index)];
    }

    /// 写盘：首行记录数 + 每条记录调用 T::write
    void save(const std::string& path) const {
        std::ofstream out(path);
        out << size() << '\n';
        for (std::size_t i = 0; i < size(); ++i) {
            (*this)[i].write(out);
        }
    }

    /// 读盘：清空后按记录数循环 T::read
    void load(const std::string& path) {
        std::ifstream in(path);
        clear();
        std::size_t n;
        in >> n;
        in.ignore();
        for (std::size_t i = 0; i < n; ++i) {
            T item;
            item.read(in);
            add(item);
        }
    }
};