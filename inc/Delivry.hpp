#ifndef DELIVERY_HPP
#define DELIVERY_HPP

#include <cstdint>

enum class DeliveryStatus {
    Pending,
    Assigned,
    InTransit,
    Delivered,
    Cancelled
};

class Delivery {
private:
    int id;
    int sourceLocationId;
    int destinationLocationId;
    std::int64_t deadlineUnixSeconds;
    int priority; // Lower value means higher priority.
    double weightKg;
    DeliveryStatus status;

public:
    Delivery(int id,
             int sourceLocationId,
             int destinationLocationId,
             std::int64_t deadlineUnixSeconds,
             int priority,
             double weightKg,
             DeliveryStatus status = DeliveryStatus::Pending)
        : id(id),
          sourceLocationId(sourceLocationId),
          destinationLocationId(destinationLocationId),
          deadlineUnixSeconds(deadlineUnixSeconds),
          priority(priority),
          weightKg(weightKg),
          status(status) {}

    int getId() const {
        return id;
    }

    int getSourceLocationId() const {
        return sourceLocationId;
    }

    int getDestinationLocationId() const {
        return destinationLocationId;
    }

    std::int64_t getDeadlineUnixSeconds() const {
        return deadlineUnixSeconds;
    }

    int getPriority() const {
        return priority;
    }

    double getWeightKg() const {
        return weightKg;
    }

    DeliveryStatus getStatus() const {
        return status;
    }

    void setStatus(DeliveryStatus newStatus) {
        status = newStatus;
    }
};

#endif