#pragma once

#include "sports_club/domain.hpp"

#include <deque>
#include <string>

namespace sports_club {

class SportsClub {
public:
    explicit SportsClub(std::string club_name, int facility_capacity = 40);

    // Raw pointers in the domain model refer to objects owned by this facade or
    // by the caller. Moving/copying the facade would invalidate those links.
    SportsClub(const SportsClub&) = delete;
    SportsClub& operator=(const SportsClub&) = delete;
    SportsClub(SportsClub&&) = delete;
    SportsClub& operator=(SportsClub&&) = delete;

    int register_member(const std::string& name, const std::string& email);
    void deactivate_member(int member_id);
    int create_session(const std::string& title, int start_minute, int duration_minutes, int capacity);
    void buy_membership(int member_id, const MembershipPlan& plan, int start_day);
    Reservation book_session(int member_id, int session_id, int day);
    void cancel_booking(Reservation& reservation);
    Payment collect_payment(int member_id, double amount);
    CheckIn check_in(int member_id, int day, int minute);
    void check_out();
    std::string report() const;

    int member_count() const noexcept;
    int session_count() const noexcept;
    double revenue() const;
    const std::deque<Member>& members() const noexcept;
    const Schedule& schedule() const noexcept;

private:
    std::string name_;
    int next_member_id_{1};
    int next_session_id_{1};
    int current_day_{0};
    std::deque<Member> members_;
    Schedule schedule_;
    Facility main_facility_;
    MembershipService membership_service_;
    PaymentService payment_service_;
    ScheduleService schedule_service_;
};

}  // namespace sports_club
