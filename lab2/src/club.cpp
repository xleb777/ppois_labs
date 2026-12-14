#include "sports_club/SportsClub.hpp"

#include <algorithm>
#include <sstream>

namespace sports_club {

SportsClub::SportsClub(std::string club_name, int facility_capacity)
    : name_(std::move(club_name)),
      main_facility_{"Main hall", facility_capacity, 0, false},
      schedule_service_{schedule_, 1, 0} {
    if (name_.empty() || facility_capacity <= 0) throw ValidationException("Клубу нужны название и положительная вместимость");
}

int SportsClub::register_member(const std::string& name, const std::string& email) {
    if (name.empty() || email.find('@') == std::string::npos) throw ValidationException("Имя или адрес электронной почты некорректны");
    for (const auto& member : members_) {
        if (member.email == email) throw DuplicateMemberException("Участник с таким адресом уже зарегистрирован");
    }
    Member member;
    member.id = next_member_id_++;
    member.name = name;
    member.email = email;
    members_.push_back(member);
    return member.id;
}

void SportsClub::deactivate_member(int member_id) {
    for (auto& member : members_) {
        if (member.id == member_id) {
            member.deactivate();
            return;
        }
    }
    throw MemberNotFoundException("Участник не найден");
}

int SportsClub::create_session(const std::string& title, int start_minute, int duration_minutes, int capacity) {
    if (title.empty() || start_minute < 0 || duration_minutes <= 0 || start_minute + duration_minutes > 1440 || capacity <= 0)
        throw ValidationException("Параметры тренировки некорректны");
    TrainingSession session;
    session.id = next_session_id_++;
    session.title = title;
    session.start_minute = start_minute;
    session.duration_minutes = duration_minutes;
    session.capacity = capacity;
    TimeSlot candidate{start_minute, start_minute + duration_minutes, current_day_};
    if (schedule_.has_conflict(candidate)) throw ScheduleConflictException("В выбранное время уже есть тренировка");
    schedule_.add_session(session);
    return session.id;
}

void SportsClub::buy_membership(int member_id, const MembershipPlan& plan, int start_day) {
    const auto found = std::find_if(members_.begin(), members_.end(), [&](const auto& item) { return item.id == member_id; });
    if (found == members_.end()) throw MemberNotFoundException("Участник не найден");
    if (!found->active) throw ValidationException("Неактивный участник не может купить абонемент");
    membership_service_.create(*found, plan, start_day);
}

Reservation SportsClub::book_session(int member_id, int session_id, int day) {
    const auto member = std::find_if(members_.begin(), members_.end(), [&](const auto& item) { return item.id == member_id; });
    if (member == members_.end()) throw MemberNotFoundException("Участник не найден");
    if (!member->active) throw ValidationException("Участник неактивен");
    if (membership_service_.find_active(*member, day) == nullptr) throw MembershipExpiredException("Для записи нужен действующий абонемент");
    return schedule_service_.reserve(*member, session_id);
}

void SportsClub::cancel_booking(Reservation& reservation) { schedule_service_.cancel(reservation); }

Payment SportsClub::collect_payment(int member_id, double amount) {
    const auto member = std::find_if(members_.begin(), members_.end(), [&](const auto& item) { return item.id == member_id; });
    if (member == members_.end()) throw MemberNotFoundException("Участник не найден");
    return payment_service_.collect(*member, amount);
}

CheckIn SportsClub::check_in(int member_id, int day, int minute) {
    const auto member = std::find_if(members_.begin(), members_.end(), [&](const auto& item) { return item.id == member_id; });
    if (member == members_.end()) throw MemberNotFoundException("Участник не найден");
    if (!member->active) throw ValidationException("Участник неактивен");
    Membership* membership = membership_service_.find_active(*member, day);
    if (membership == nullptr) throw MembershipExpiredException("Нет действующего абонемента");
    if (minute < 0 || minute >= 1440) throw ValidationException("Время посещения некорректно");
    main_facility_.admit();
    membership->consume_visit(day);
    current_day_ = day;
    return CheckIn{&*member, day, minute};
}

void SportsClub::check_out() { main_facility_.release(); }

std::string SportsClub::report() const {
    std::ostringstream output;
    output << "Клуб: " << name_ << '\n'
           << "Участников: " << members_.size() << '\n'
           << "Тренировок: " << schedule_.sessions.size() << '\n'
           << "Посетителей в зале: " << main_facility_.occupancy << '/' << main_facility_.capacity << '\n'
           << "Выручка: " << payment_service_.revenue();
    return output.str();
}

int SportsClub::member_count() const noexcept { return static_cast<int>(members_.size()); }
int SportsClub::session_count() const noexcept { return static_cast<int>(schedule_.sessions.size()); }
double SportsClub::revenue() const { return payment_service_.revenue(); }
const std::deque<Member>& SportsClub::members() const noexcept { return members_; }
const Schedule& SportsClub::schedule() const noexcept { return schedule_; }

}  // namespace sports_club
