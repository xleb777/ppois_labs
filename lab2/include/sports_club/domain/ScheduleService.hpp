#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"
#include "sports_club/domain/Reservation.hpp"
#include "sports_club/domain/Schedule.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct ScheduleService {
    Schedule& schedule;
    int reservation_sequence{1};
    int today{0};

    Reservation reserve(Member& member, int session_id) {
        auto& session = schedule.find_session(session_id);
        session.enroll(member);
        Reservation result;
        result.id = reservation_sequence++;
        result.member = &member;
        result.session = &session;
        result.state = "confirmed";
        return result;
    }
    void cancel(Reservation& reservation) {
        if (reservation.state == "cancelled") throw BookingNotFoundException("Запись уже отменена");
        if (reservation.session == nullptr || reservation.member == nullptr) throw BookingNotFoundException("Запись не содержит связанных объектов");
        reservation.session->remove(*reservation.member);
        reservation.cancel();
    }
};

}  // namespace sports_club
