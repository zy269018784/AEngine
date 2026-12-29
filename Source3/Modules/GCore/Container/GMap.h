// GMap.h
#pragma once
#include <GCore/GExport.h>
#include <functional>
#include <utility>
#include <stdexcept>
#include <cstddef>

namespace GCore
{
    template<typename Key, typename Value, typename Hash = std::hash<Key>, typename Equal = std::equal_to<Key>>
    class GEXPORT GMap {
    private:
        struct Entry {
            bool Occupied;
            bool Tombstone;
            Key   Key_;
            Value Value_;
            Entry() : Occupied(false), Tombstone(false), Key_(), Value_() {}
        };

        Entry* Slots_;
        size_t Size_;
        size_t Capacity_;
        size_t Tombstones_;
        Hash   Hasher_;
        Equal  Equals_;

        static constexpr size_t DEFAULT_CAPACITY = 8;

        static size_t NextPowerOfTwo(size_t N) {
            size_t P = 1;
            while (P < N) P <<= 1;
            return P;
        }

        size_t HashKey(const Key& K) const {
            return Hasher_(K) & (Capacity_ - 1);
        }

        // 查找槽位：返回第一个匹配的槽位；若不存在，返回应插入的位置
        size_t FindSlot(const Key& K) const {
            size_t Idx = HashKey(K);
            size_t FirstTombstone = static_cast<size_t>(-1);
            for (size_t i = 0; i < Capacity_; ++i) {
                const Entry& E = Slots_[(Idx + i) & (Capacity_ - 1)];
                if (!E.Occupied && !E.Tombstone) {
                    return FirstTombstone != static_cast<size_t>(-1)
                               ? FirstTombstone
                               : ((Idx + i) & (Capacity_ - 1));
                }
                if (E.Occupied && Equals_(E.Key_, K)) {
                    return (Idx + i) & (Capacity_ - 1);
                }
                if (E.Tombstone && FirstTombstone == static_cast<size_t>(-1)) {
                    FirstTombstone = (Idx + i) & (Capacity_ - 1);
                }
            }
            return FirstTombstone; // 表满且无匹配（有墓碑时返回可复用槽位）
        }

        void Rehash(size_t NewCapacity) {
            Entry* OldSlots = Slots_;
            size_t OldCapacity = Capacity_;

            Slots_ = static_cast<Entry*>(operator new(NewCapacity * sizeof(Entry)));
            for (size_t i = 0; i < NewCapacity; ++i) {
                new (&Slots_[i]) Entry();
            }
            Capacity_ = NewCapacity;
            Size_ = 0;
            Tombstones_ = 0;

            for (size_t i = 0; i < OldCapacity; ++i) {
                Entry& E = OldSlots[i];
                if (E.Occupied) {
                    size_t Idx = HashKey(E.Key_);
                    while (Slots_[Idx].Occupied) {
                        Idx = (Idx + 1) & (Capacity_ - 1);
                    }
                    new (&Slots_[Idx].Key_)   Key(std::move(E.Key_));
                    new (&Slots_[Idx].Value_) Value(std::move(E.Value_));
                    Slots_[Idx].Occupied = true;
                    ++Size_;
                }
                E.Key_.~Key();
                E.Value_.~Value();
                E.~Entry();
            }
            operator delete(OldSlots);
        }

        void EnsureCapacity() {
            // 负载因子 > 0.7 或墓碑过多时重哈希
            if ((Size_ + Tombstones_ + 1) * 10 >= Capacity_ * 7) {
                size_t NewCap = (Size_ + 1) * 2 > Capacity_ * 2
                                    ? NextPowerOfTwo(Size_ + 1)
                                    : Capacity_ * 2;
                Rehash(NewCap);
            }
        }

        void InsertRaw(const Key& K, const Value& V) {
            size_t Idx = FindSlot(K);
            if (Slots_[Idx].Occupied) {
                Slots_[Idx].Value_ = V;
                return;
            }
            if (Slots_[Idx].Tombstone) --Tombstones_;
            new (&Slots_[Idx].Key_)   Key(K);
            new (&Slots_[Idx].Value_) Value(V);
            Slots_[Idx].Occupied  = true;
            Slots_[Idx].Tombstone = false;
            ++Size_;
        }

        void InsertRaw(Key&& K, Value&& V) {
            size_t Idx = FindSlot(K);
            if (Slots_[Idx].Occupied) {
                Slots_[Idx].Value_ = std::move(V);
                return;
            }
            if (Slots_[Idx].Tombstone) --Tombstones_;
            new (&Slots_[Idx].Key_)   Key(std::move(K));
            new (&Slots_[Idx].Value_) Value(std::move(V));
            Slots_[Idx].Occupied  = true;
            Slots_[Idx].Tombstone = false;
            ++Size_;
        }

        void InitSlots(size_t Capacity) {
            Slots_ = static_cast<Entry*>(operator new(Capacity * sizeof(Entry)));
            for (size_t i = 0; i < Capacity; ++i) {
                new (&Slots_[i]) Entry();
            }
            Capacity_ = Capacity;
            Size_ = 0;
            Tombstones_ = 0;
        }

        void DestroyAll() {
            if (!Slots_) return;
            for (size_t i = 0; i < Capacity_; ++i) {
                if (Slots_[i].Occupied) {
                    Slots_[i].Key_.~Key();
                    Slots_[i].Value_.~Value();
                }
                Slots_[i].~Entry();
            }
            operator delete(Slots_);
            Slots_ = nullptr;
            Size_ = 0;
            Capacity_ = 0;
            Tombstones_ = 0;
        }

    public:
        // ========== 迭代器 ==========
        template<bool IsConst>
        class IteratorBase {
        private:
            Entry* Ptr;
            Entry* EndPtr;
            friend class GMap;

            void SkipEmpty() {
                while (Ptr < EndPtr && !Ptr->Occupied) ++Ptr;
            }

        public:
            using iterator_category = std::forward_iterator_tag;
            using value_type = std::pair<const Key, Value>;
            using difference_type = ptrdiff_t;
            using pointer = typename std::conditional<IsConst, const value_type*, value_type*>::type;
            using reference = typename std::conditional<IsConst, const value_type&, value_type&>::type;

            IteratorBase(Entry* Ptr = nullptr, Entry* EndPtr = nullptr)
                : Ptr(Ptr), EndPtr(EndPtr) { SkipEmpty(); }

            reference operator*() const {
                return *reinterpret_cast<pointer>(&Ptr->Key_);
            }
            pointer operator->() const { return &(**this); }

            IteratorBase& operator++() { ++Ptr; SkipEmpty(); return *this; }
            IteratorBase operator++(int) { IteratorBase Tmp = *this; ++(*this); return Tmp; }

            bool operator==(const IteratorBase& Other) const { return Ptr == Other.Ptr; }
            bool operator!=(const IteratorBase& Other) const { return Ptr != Other.Ptr; }
        };

        using iterator = IteratorBase<false>;
        using const_iterator = IteratorBase<true>;

        // ========== 构造与析构 ==========
        GMap() : Slots_(nullptr), Size_(0), Capacity_(0), Tombstones_(0) {}

        explicit GMap(size_t ReserveCount) : GMap() {
            InitSlots(NextPowerOfTwo(std::max(ReserveCount * 2, DEFAULT_CAPACITY)));
        }

        GMap(std::initializer_list<std::pair<Key, Value>> Init) : GMap() {
            InitSlots(NextPowerOfTwo(std::max(Init.size() * 2, DEFAULT_CAPACITY)));
            for (const auto& P : Init) {
                Insert(P.first, P.second);
            }
        }

        GMap(const GMap& Other) : GMap() {
            InitSlots(std::max(Other.Capacity_, DEFAULT_CAPACITY));
            for (const auto& P : Other) {
                Insert(P.first, P.second);
            }
        }

        GMap(GMap&& Other) noexcept
            : Slots_(Other.Slots_), Size_(Other.Size_),
              Capacity_(Other.Capacity_), Tombstones_(Other.Tombstones_) {
            Other.Slots_ = nullptr;
            Other.Size_ = 0;
            Other.Capacity_ = 0;
            Other.Tombstones_ = 0;
        }

        ~GMap() { DestroyAll(); }

        // ========== 赋值操作 ==========
        GMap& operator=(const GMap& Other) {
            if (this != &Other) {
                GMap Tmp(Other);
                Swap(Tmp);
            }
            return *this;
        }

        GMap& operator=(GMap&& Other) noexcept {
            if (this != &Other) {
                DestroyAll();
                Slots_ = Other.Slots_;
                Size_ = Other.Size_;
                Capacity_ = Other.Capacity_;
                Tombstones_ = Other.Tombstones_;
                Other.Slots_ = nullptr;
                Other.Size_ = 0;
                Other.Capacity_ = 0;
                Other.Tombstones_ = 0;
            }
            return *this;
        }

        // ========== 容量 ==========
        size_t GetSize() const { return Size_; }
        size_t GetCapacity() const { return Capacity_; }
        bool IsEmpty() const { return Size_ == 0; }

        void Reserve(size_t NewCapacity) {
            size_t Cap = NextPowerOfTwo(std::max(NewCapacity, DEFAULT_CAPACITY));
            if (Cap > Capacity_) {
                Rehash(Cap);
            }
        }

        // ========== 元素访问 ==========
        Value& At(const Key& K) {
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) throw std::out_of_range("GMap::At(): key not found");
            return Slots_[Idx].Value_;
        }
        const Value& At(const Key& K) const {
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) throw std::out_of_range("GMap::At(): key not found");
            return Slots_[Idx].Value_;
        }

        Value& operator[](const Key& K) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) {
                if (Slots_[Idx].Tombstone) --Tombstones_;
                new (&Slots_[Idx].Key_)   Key(K);
                new (&Slots_[Idx].Value_) Value();
                Slots_[Idx].Occupied  = true;
                Slots_[Idx].Tombstone = false;
                ++Size_;
            }
            return Slots_[Idx].Value_;
        }

        Value& operator[](Key&& K) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) {
                if (Slots_[Idx].Tombstone) --Tombstones_;
                new (&Slots_[Idx].Key_)   Key(std::move(K));
                new (&Slots_[Idx].Value_) Value();
                Slots_[Idx].Occupied  = true;
                Slots_[Idx].Tombstone = false;
                ++Size_;
            }
            return Slots_[Idx].Value_;
        }

        // ========== 插入与移除 ==========
        bool Insert(const Key& K, const Value& V) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            bool Existed = Slots_[Idx].Occupied;
            InsertRaw(K, V);
            return !Existed; // 返回 true 表示新增
        }

        bool Insert(Key&& K, Value&& V) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            bool Existed = Slots_[Idx].Occupied;
            InsertRaw(std::move(K), std::move(V));
            return !Existed;
        }

        bool Remove(const Key& K) {
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) return false;
            Slots_[Idx].Key_.~Key();
            Slots_[Idx].Value_.~Value();
            Slots_[Idx].Occupied  = false;
            Slots_[Idx].Tombstone = true;
            ++Tombstones_;
            --Size_;
            return true;
        }

        void Clear() {
            for (size_t i = 0; i < Capacity_; ++i) {
                if (Slots_[i].Occupied) {
                    Slots_[i].Key_.~Key();
                    Slots_[i].Value_.~Value();
                }
                Slots_[i].Occupied  = false;
                Slots_[i].Tombstone = false;
            }
            Size_ = 0;
            Tombstones_ = 0;
        }

        // ========== 查找 ==========
        iterator Find(const Key& K) {
            if (Capacity_ == 0) return End();
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) return End();
            return iterator(&Slots_[Idx], &Slots_[Capacity_]);
        }

        const_iterator Find(const Key& K) const {
            if (Capacity_ == 0) return End();
            size_t Idx = FindSlot(K);
            if (!Slots_[Idx].Occupied) return End();
            return const_iterator(const_cast<Entry*>(&Slots_[Idx]),
                                  const_cast<Entry*>(&Slots_[Capacity_]));
        }

        bool Contains(const Key& K) const {
            return Find(K) != End();
        }

        // ========== 其他 ==========
        void Swap(GMap& Other) noexcept {
            std::swap(Slots_, Other.Slots_);
            std::swap(Size_, Other.Size_);
            std::swap(Capacity_, Other.Capacity_);
            std::swap(Tombstones_, Other.Tombstones_);
        }

        // ========== 迭代器支持 ==========
        iterator Begin() { return iterator(Slots_, Slots_ + Capacity_); }
        iterator End()   { return iterator(Slots_ + Capacity_, Slots_ + Capacity_); }
        const_iterator Begin() const { return const_iterator(Slots_, Slots_ + Capacity_); }
        const_iterator End()   const { return const_iterator(Slots_ + Capacity_, Slots_ + Capacity_); }
        const_iterator CBegin() const { return Begin(); }
        const_iterator CEnd()   const { return End(); }

        iterator begin() { return Begin(); }
        iterator end()   { return End(); }
        const_iterator begin() const { return Begin(); }
        const_iterator end()   const { return End(); }
        const_iterator cbegin() const { return CBegin(); }
        const_iterator cend()   const { return CEnd(); }
    };
}