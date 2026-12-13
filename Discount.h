#pragma once


class DiscountPolicy {

public:

    virtual long long calculateDiscount(long long subtotal) const = 0;

    virtual ~DiscountPolicy() = default;

};


class NoDiscount : public DiscountPolicy {

public:

    long long calculateDiscount(long long subtotal) const override;

};


class FixedDiscount : public DiscountPolicy {

private:

    long long amount;

public:

    explicit FixedDiscount(long long amount);

    long long calculateDiscount(long long subtotal) const override;

};


class PercentageDiscount : public DiscountPolicy {

private:

    int percentage;

public:

    explicit PercentageDiscount(int percentage);

    long long calculateDiscount(long long subtotal) const override;

};

