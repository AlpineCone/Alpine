// The same storage as storage.tempra, for comparison.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <memory>
#include <vector>
using Kind = uintptr_t;
template <class T> void mark() { static char here; asm volatile("" : : "r"(&here)); }
template <class T> Kind kindOf() { return reinterpret_cast<Kind>(&mark<T>); }
struct Id { uint32_t index, generation; };
struct Home { uint32_t generation, table, row; };
struct Column {
  virtual ~Column() = default;
  virtual Kind kind() const = 0;
  virtual void* list() = 0;
  virtual std::unique_ptr<Column> makeEmpty() const = 0;
  virtual void moveTo(size_t row, Column& other) = 0;
  virtual void remove(size_t row) = 0;
};
template <class T> struct ColumnOf final : Column {
  std::vector<T> items;
  Kind kind() const override { return kindOf<T>(); }
  void* list() override { return &items; }
  std::unique_ptr<Column> makeEmpty() const override { return std::make_unique<ColumnOf<T>>(); }
  void moveTo(size_t row, Column& other) override { static_cast<std::vector<T>*>(other.list())->push_back(std::move(items.at(row))); remove(row); }
  void remove(size_t row) override { if (row + 1 != items.size()) items.at(row) = std::move(items.back()); items.pop_back(); }
};
struct Table {
  std::vector<std::unique_ptr<Column>> columns;
  std::vector<Id> objects;
  Column* find(Kind k) { for (auto& c : columns) if (c->kind() == k) return c.get(); return nullptr; }
  template <class T> T* start() { Column* c = find(kindOf<T>()); return c ? static_cast<std::vector<T>*>(c->list())->data() : nullptr; }
};
struct World {
  std::vector<Home> homes; std::vector<uint32_t> unused; std::vector<std::unique_ptr<Table>> tables;
  size_t findTable(const std::vector<Kind>& kinds) {
    for (size_t i = 0; i < tables.size(); ++i) {
      auto& c = tables[i]->columns; bool same = c.size() == kinds.size();
      for (size_t j = 0; same && j < kinds.size(); ++j) same = c[j]->kind() == kinds[j];
      if (same) return i;
    }
    return tables.size();
  }
  template <class T> void put(size_t t, T v) { static_cast<std::vector<T>*>(tables[t]->find(kindOf<T>())->list())->push_back(std::move(v)); }
  template <class... T> Id add(T... v) {
    std::vector<Kind> kinds{kindOf<T>()...}; std::sort(kinds.begin(), kinds.end());
    size_t t = findTable(kinds);
    if (t == tables.size()) { auto table = std::make_unique<Table>(); (table->columns.push_back(std::make_unique<ColumnOf<T>>()), ...); sortColumns(*table); tables.push_back(std::move(table)); }
    (put(t, std::move(v)), ...);
    uint32_t index; if (unused.empty()) { index = homes.size(); homes.push_back({0, 0, 0}); } else { index = unused.back(); unused.pop_back(); }
    homes[index].table = t; homes[index].row = tables[t]->objects.size();
    Id id{index, homes[index].generation}; tables[t]->objects.push_back(id); return id;
  }
  static void sortColumns(Table& t) { std::sort(t.columns.begin(), t.columns.end(), [](auto& a, auto& b) { return a->kind() < b->kind(); }); }
  bool has(Id o) const { return o.index < homes.size() && homes[o.index].generation == o.generation; }
  void leave(Home h) { auto& o = tables[h.table]->objects; o[h.row] = o.back(); o.pop_back(); if (h.row < o.size()) homes[o[h.row].index].row = h.row; }
  bool remove(Id o) { if (!has(o)) return false; Home h = homes[o.index]; for (auto& c : tables[h.table]->columns) c->remove(h.row); leave(h); ++homes[o.index].generation; unused.push_back(o.index); return true; }
  template <class T> T* get(Id o) { if (!has(o)) return nullptr; Home h = homes[o.index]; T* s = tables[h.table]->start<T>(); return s ? s + h.row : nullptr; }
  template <class T> void give(Id o, T v) {
    if (!has(o)) return; Home h = homes[o.index];
    if (T* old = get<T>(o)) { *old = std::move(v); return; }
    std::vector<Kind> kinds; for (auto& c : tables[h.table]->columns) kinds.push_back(c->kind()); kinds.push_back(kindOf<T>()); std::sort(kinds.begin(), kinds.end());
    size_t t = findTable(kinds);
    if (t == tables.size()) { auto table = std::make_unique<Table>(); for (auto& c : tables[h.table]->columns) table->columns.push_back(c->makeEmpty()); table->columns.push_back(std::make_unique<ColumnOf<T>>()); sortColumns(*table); tables.push_back(std::move(table)); }
    Table& to = *tables[t]; for (auto& c : tables[h.table]->columns) c->moveTo(h.row, *to.find(c->kind()));
    uint32_t row = to.objects.size(); to.objects.push_back(o); leave(h); homes[o.index].table = t; homes[o.index].row = row; put(t, std::move(v));
  }
  template <class... T, class F> void forEach(F work) {
    for (auto& t : tables) { std::tuple<T*...> s{t->template start<T>()...}; if ((!std::get<T*>(s) || ...)) continue;
      size_t n = t->objects.size(); for (size_t i = 0; i < n; ++i) work(std::get<T*>(s)[i]...); }
  }
};
struct Vector { float x, y, z; Vector operator+(Vector o) const { return {x + o.x, y + o.y, z + o.z}; } Vector operator*(float f) const { return {x * f, y * f, z * f}; } };
struct Place { Vector value; }; struct Speed { Vector perSecond; }; struct Heavy { float pull; }; struct Health { int points; };
template <class F> double best(int rounds, F work) { double least = 1e9; for (int i = 0; i < rounds; ++i) { auto a = std::chrono::steady_clock::now(); work(); least = std::min(least, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count()); } return least; }
int main(int argc, char**) {
  const int count = 1000000; World world; std::vector<Id> all; const float seconds = argc * 0.01f;
  printf("make            %.3f ms\n", best(1, [&] { for (int i = 0; i < count; ++i) { float f = i % 1000; Place p{{f, f, f}}; Speed s{{1, f, 2}}; all.push_back(i % 2 == 0 ? world.add(p, s) : world.add(p, s, Heavy{1})); } }));
  printf("move            %.3f ms\n", best(50, [&] { world.forEach<Place, Speed>([&](Place& p, const Speed& s) { p.value = p.value + s.perSecond * seconds; }); }));
  printf("fall (half)     %.3f ms\n", best(50, [&] { world.forEach<Place, Speed, Heavy>([&](Place& p, Speed& s, const Heavy& h) { s.perSecond.y -= h.pull * seconds; if (p.value.y < 0) { p.value.y = 0; s.perSecond.y = -s.perSecond.y; } }); }));
  float sum = 0;
  printf("look up         %.3f ms\n", best(5, [&] { int64_t index = 7; for (int i = 0; i < count; ++i) { index = (index * 7919 + 13) % count; if (Place* p = world.get<Place>(all[index])) sum += p->value.x; } }));
  printf("give to a tenth %.3f ms\n", best(1, [&] { for (int i = 0; i < count / 10; ++i) world.give(all[i], Health{i}); }));
  printf("remove          %.3f ms\n", best(1, [&] { for (Id id : all) world.remove(id); }));
  printf("%d %zu\n", sum > 0, world.homes.size() - world.unused.size());
}
