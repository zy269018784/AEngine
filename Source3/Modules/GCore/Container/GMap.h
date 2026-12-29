// GMap.h
#pragma once
#include <GCore/GExport.h>
#include <functional>
#include <utility>
#include <stdexcept>
#include <cstddef>
#include <algorithm>
#include <cassert>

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

        size_t FindSlot(const Key& K) const {
            if (Capacity_ == 0) return 0;
            size_t Idx = HashKey(K);
            size_t FirstTombstone = Capacity_;
            for (size_t i = 0; i < Capacity_; ++i) {
                const Entry& E = Slots_[(Idx + i) & (Capacity_ - 1)];
                if (!E.Occupied && !E.Tombstone) {
                    return FirstTombstone != Capacity_
                               ? FirstTombstone
                               : ((Idx + i) & (Capacity_ - 1));
                }
                if (E.Occupied && Equals_(E.Key_, K)) {
                    return (Idx + i) & (Capacity_ - 1);
                }
                if (E.Tombstone && FirstTombstone == Capacity_) {
                    FirstTombstone = (Idx + i) & (Capacity_ - 1);
                }
            }
            return FirstTombstone;
        }

        void Rehash(size_t NewCapacity) {
            NewCapacity = NextPowerOfTwo(NewCapacity);
            if (NewCapacity < DEFAULT_CAPACITY) NewCapacity = DEFAULT_CAPACITY;

            Entry* OldSlots = Slots_;
            size_t OldCapacity = Capacity_;

            Slots_ = static_cast<Entry*>(operator new(NewCapacity * sizeof(Entry)));
            for (size_t i = 0; i < NewCapacity; ++i) {
                new (&Slots_[i]) Entry();
            }
            Capacity_ = NewCapacity;
            Size_ = 0;
            Tombstones_ = 0;

            if (OldSlots) {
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
        }

        void EnsureCapacity() {
            if (Capacity_ == 0) {
                InitSlots(DEFAULT_CAPACITY);
                return;
            }
            if ((Size_ + Tombstones_ + 1) * 10 >= Capacity_ * 7) {
                size_t NewCap = Capacity_ * 2;
                while (NewCap < (Size_ + 1) * 2) NewCap <<= 1;
                Rehash(NewCap);
            }
        }

        void InsertRaw(const Key& K, const Value& V) {
            size_t Idx = FindSlot(K);
            assert(Idx < Capacity_ && "GMap full");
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
            assert(Idx < Capacity_ && "GMap full");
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
            Capacity = NextPowerOfTwo(std::max(Capacity, DEFAULT_CAPACITY));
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

        size_t GetSize() const { return Size_; }
        size_t GetCapacity() const { return Capacity_; }
        bool IsEmpty() const { return Size_ == 0; }

        void Reserve(size_t NewCapacity) {
            size_t Cap = NextPowerOfTwo(std::max(NewCapacity, DEFAULT_CAPACITY));
            if (Cap > Capacity_) {
                Rehash(Cap);
            }
        }

        Value& At(const Key& K) {
            if (Capacity_ == 0) throw std::out_of_range("GMap::At(): key not found");
            size_t Idx = FindSlot(K);
            if (Idx >= Capacity_ || !Slots_[Idx].Occupied)
                throw std::out_of_range("GMap::At(): key not found");
            return Slots_[Idx].Value_;
        }
        const Value& At(const Key& K) const {
            if (Capacity_ == 0) throw std::out_of_range("GMap::At(): key not found");
            size_t Idx = FindSlot(K);
            if (Idx >= Capacity_ || !Slots_[Idx].Occupied)
                throw std::out_of_range("GMap::At(): key not found");
            return Slots_[Idx].Value_;
        }

        Value& operator[](const Key& K) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            assert(Idx < Capacity_ && "GMap full");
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
            assert(Idx < Capacity_ && "GMap full");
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

        const Value& operator[](const Key& K) const {
            if (Capacity_ == 0) throw std::out_of_range("GMap::operator[](): key not found");
            size_t Idx = FindSlot(K);
            if (Idx >= Capacity_ || !Slots_[Idx].Occupied)
                throw std::out_of_range("GMap::operator[](): key not found");
            return Slots_[Idx].Value_;
        }

        bool Insert(const Key& K, const Value& V) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            assert(Idx < Capacity_ && "GMap full");
            bool Existed = Slots_[Idx].Occupied;
            InsertRaw(K, V);
            return !Existed;
        }

        bool Insert(Key&& K, Value&& V) {
            EnsureCapacity();
            size_t Idx = FindSlot(K);
            assert(Idx < Capacity_ && "GMap full");
            bool Existed = Slots_[Idx].Occupied;
            InsertRaw(std::move(K), std::move(V));
            return !Existed;
        }

        bool Remove(const Key& K) {
            if (Capacity_ == 0) return false;
            size_t Idx = FindSlot(K);
            if (Idx >= Capacity_ || !Slots_[Idx].Occupied) return false;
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

        iterator Find(const Key& K) {
            if (Capacity_ == 0) return End();
            size_t Idx = FindSlot(K);
            if (Idx >= Capacity_ || !Slots_[Idx].Occupied) return End();
            return iterator(&Slots_[Idx], &Slots_[Capacity_]);
        }

        const_iterator Find(const Key& K) const {
            if (Capacity_ == 0) return End();
            size_t Idx = FindSlot(K);
            if (Idx >= Capacity_ || !Slots_[Idx].Occupied) return End();
            return const_iterator(const_cast<Entry*>(&Slots_[Idx]),
                                  const_cast<Entry*>(&Slots_[Capacity_]));
        }

        bool Contains(const Key& K) const {
            return Find(K) != End();
        }

        void Swap(GMap& Other) noexcept {
            std::swap(Slots_, Other.Slots_);
            std::swap(Size_, Other.Size_);
            std::swap(Capacity_, Other.Capacity_);
            std::swap(Tombstones_, Other.Tombstones_);
        }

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