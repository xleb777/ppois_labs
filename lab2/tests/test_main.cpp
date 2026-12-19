#include "sports_club/SportsClub.hpp"

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

using TestFunction = void (*)();
using TestCase = std::pair<std::string, TestFunction>;
std::vector<TestCase>& registry() { static std::vector<TestCase> tests; return tests; }
bool register_test(const char* name, TestFunction function) {
    registry().emplace_back(name, function);
    return true;
}

#define TEST(name) static void name(); [[maybe_unused]] static const bool registrar_##name = register_test(#name, &name); static void name()
#define REQUIRE(condition) do { if (!(condition)) throw std::runtime_error(std::string("REQUIRE failed: ") + #condition); } while (false)
#define REQUIRE_EQ(left, right) do { if (!((left) == (right))) throw std::runtime_error(std::string("REQUIRE_EQ failed: ") + #left + " == " + #right); } while (false)
#define REQUIRE_NEAR(left, right, epsilon) do { if (std::fabs((left) - (right)) > (epsilon)) throw std::runtime_error(std::string("REQUIRE_NEAR failed: ") + #left + " ~= " + #right); } while (false)
#define REQUIRE_THROW(statement, exception_type) do { bool caught = false; try { statement; } catch (const exception_type&) { caught = true; } if (!caught) throw std::runtime_error(std::string("Expected exception: ") + #exception_type); } while (false)

using namespace sports_club;

static_assert(!std::is_copy_constructible<SportsClub>::value, "SportsClub must not be copied");
static_assert(!std::is_move_constructible<SportsClub>::value, "SportsClub must not be moved");

TEST(exception_hierarchy_behaviour) {
    ClubException base("base error");
    InvalidCredentialsException credentials("wrong credentials");
    REQUIRE_EQ(std::string(base.what()), "base error");
    REQUIRE_EQ(std::string(credentials.what()), "wrong credentials");
}

TEST(member_behaviour) {
    Member member{1, "Анна", "anna@example.org"};
    member.deactivate(); REQUIRE(!member.active);
    member.activate(); REQUIRE(member.active);
    member.add_points(10); REQUIRE_EQ(member.loyalty_points, 10);
    REQUIRE_THROW(member.add_points(0), ValidationException);
}

TEST(membership_plan_behaviour) {
    MembershipPlan plan{"Стандарт", 1200.0, 30, 12};
    REQUIRE_NEAR(plan.price_for_months(3), 3600.0, 0.001);
    REQUIRE(plan.permits_visits(12)); REQUIRE(!plan.permits_visits(13));
    REQUIRE_THROW(plan.price_for_months(0), ValidationException);
    MembershipPlan unlimited{"Безлимит", 500.0, 30, 0};
    REQUIRE(unlimited.permits_visits(100));
}

TEST(membership_behaviour) {
Member member{1, "Тест", "test@example.org"};
    Membership membership; membership.member = &member;
    membership.renew({"Пробный", 100.0, 10, 2}, 5);
    REQUIRE(membership.active_on(5)); REQUIRE(membership.active_on(6));
    membership.consume_visit(5); REQUIRE_EQ(membership.visits_left, 1);
    membership.consume_visit(6); REQUIRE_EQ(membership.visits_left, 0);
    REQUIRE(!membership.active_on(7));
    REQUIRE_THROW(membership.consume_visit(7), MembershipExpiredException);
    membership.renew({"Безлимит", 100.0, 10, 0}, 10);
    REQUIRE(membership.active_on(10)); membership.consume_visit(10); REQUIRE_EQ(membership.visits_left, -1);
    membership.freeze(); REQUIRE(!membership.active_on(10));
    REQUIRE_THROW(membership.renew({"Ошибка", 1.0, 0, 1}, 0), ValidationException);
    member.deactivate(); REQUIRE(!membership.active_on(10));
}

TEST(payment_behaviour) {
Member member{2, "Плательщик", "payer@example.org"};
    Payment payment{1, &member, 500.0};
    payment.mark_paid(); REQUIRE(payment.is_successful()); REQUIRE(payment.member == &member);
    payment.refund(); REQUIRE(!payment.is_successful());
    REQUIRE_THROW(payment.refund(), PaymentFailedException);
    REQUIRE_THROW(payment.mark_paid(), PaymentFailedException);
    Payment empty{2, &member, 0.0}; REQUIRE_THROW(empty.mark_paid(), PaymentFailedException);
    Payment unpaid{3, &member, 20.0}; REQUIRE_THROW(unpaid.refund(), PaymentFailedException);
    Payment unlinked{4, nullptr, 100.0}; REQUIRE_THROW(unlinked.mark_paid(), ValidationException);
}

TEST(invoice_behaviour) {
    Invoice invoice{"INV-1", 1000.0, 20.0};
    REQUIRE_NEAR(invoice.total(), 1200.0, 0.001); invoice.settle(); REQUIRE(invoice.settled);
    Invoice invalid{"INV-2", -1.0, 0.0}; REQUIRE_THROW(invalid.total(), ValidationException);
    Invoice zero{"INV-3", 0.0, 0.0}; REQUIRE_THROW(zero.settle(), ValidationException);
}

TEST(discount_and_promo_behaviour) {
    Discount discount{"SUMMER", 25.0, 10};
    REQUIRE(discount.valid_on(10)); REQUIRE_NEAR(discount.apply(200.0, 10), 150.0, 0.001);
    REQUIRE(!discount.valid_on(11)); REQUIRE_THROW(discount.apply(100.0, 11), ValidationException);
    REQUIRE_THROW(discount.apply(-1.0, 1), ValidationException);
    PromoCode promo{"HELLO", 10.0, 1};
    REQUIRE(promo.available()); REQUIRE_NEAR(promo.redeem(100.0), 90.0, 0.001); REQUIRE(!promo.available());
    REQUIRE_THROW(promo.redeem(100.0), ValidationException);
}

TEST(attendance_behaviour) {
Member member{1, "Участник", "member@example.org"};
    TrainingSession session{5, "Йога", 600, 60, 10};
    AttendanceRecord record{&member, &session, 600, -1};
    REQUIRE_EQ(record.duration(), 0); record.finish(660); REQUIRE_EQ(record.duration(), 60);
    REQUIRE_THROW(record.finish(670), ValidationException);
    AttendanceRecord invalid{&member, &session, 600, -1}; REQUIRE_THROW(invalid.finish(599), ValidationException);
    AttendanceRecord unlinked; REQUIRE_THROW(unlinked.finish(601), ValidationException);
}

TEST(training_session_behaviour) {
TrainingSession session{1, "Йога", 600, 60, 1};
    Member first{5, "Первый", "first@example.org"};
    Member second{6, "Второй", "second@example.org"};
    REQUIRE(!session.is_full()); REQUIRE_EQ(session.remaining_places(), 1);
    session.enroll(first); REQUIRE(session.is_full()); REQUIRE_EQ(session.remaining_places(), 0);
    REQUIRE_EQ(session.participants.front(), &first);
    REQUIRE_THROW(session.enroll(first), ValidationException);
    REQUIRE_THROW(session.enroll(second), ClassFullException);
    session.remove(first); REQUIRE(!session.is_full());
    REQUIRE_THROW(session.remove(second), BookingNotFoundException);
    second.deactivate(); REQUIRE_THROW(session.enroll(second), ValidationException);
}

TEST(workout_and_exercise_behaviour) {
Exercise squat{"Приседания", 3, 10, 50.0};
    WorkoutPlan plan{"Сила", 3}; plan.add_exercise(squat); plan.add_exercise(squat);
    REQUIRE_EQ(plan.estimated_workload(), 3); REQUIRE_EQ(plan.exercises.front(), &squat);
    Exercise invalid_exercise{"", 1, 1, 1.0}; REQUIRE_THROW(plan.add_exercise(invalid_exercise), ValidationException);
    Exercise exercise{"Жим", 3, 10, 40.0}; REQUIRE_NEAR(exercise.volume_kg(), 1200.0, 0.001);
    exercise.increase_weight(2.5); REQUIRE_NEAR(exercise.weight_kg, 42.5, 0.001);
    REQUIRE_THROW(exercise.increase_weight(0.0), ValidationException);
    ExerciseSet set{8, 20.0, false, &exercise}; REQUIRE(set.exercise == &exercise);
    REQUIRE_NEAR(set.volume_kg(), 160.0, 0.001); set.complete(); REQUIRE(set.completed);
    ExerciseSet invalid{0, 20.0, false, &exercise}; REQUIRE_THROW(invalid.complete(), ValidationException);
    ExerciseSet unlinked{8, 20.0, false, nullptr}; REQUIRE_THROW(unlinked.complete(), ValidationException);
}

TEST(group_class_and_reservation_behaviour) {
Member first{10, "Первый", "one@example.org"}; Member second{11, "Второй", "two@example.org"};
    Sport pilates{"Пилатес", 1, 12};
    Coach coach{7, "Тренер", &pilates, 5};
    REQUIRE(coach.specializes_in(pilates));
    GroupClass group{"Пилатес", &coach, 1}; group.enroll(first); REQUIRE_EQ(group.participants.size(), 1U);
    REQUIRE_THROW(group.enroll(first), ClassFullException); REQUIRE_THROW(group.leave(second), BookingNotFoundException);
    group.leave(first); REQUIRE(group.participants.empty()); group.capacity = 2; group.enroll(second); REQUIRE_EQ(group.participants.front(), &second);
    GroupClass duplicate{"Мобилити", &coach, 3}; duplicate.enroll(first); REQUIRE_THROW(duplicate.enroll(first), ValidationException);
    Member invalid{0, "", ""}; REQUIRE_THROW(duplicate.enroll(invalid), ValidationException);
    TrainingSession session{3, "Растяжка", 700, 60, 2}; Reservation reservation{1, &first, &session, "pending"};
    reservation.confirm(); REQUIRE_EQ(reservation.state, "confirmed");
    REQUIRE_THROW(reservation.confirm(), ValidationException); reservation.cancel(); REQUIRE_EQ(reservation.state, "cancelled");
    REQUIRE_THROW(reservation.cancel(), ValidationException);
    Reservation unlinked; REQUIRE_THROW(unlinked.confirm(), ValidationException);
}

TEST(time_slot_and_schedule_behaviour) {
    TimeSlot first{600, 660, 1}; TimeSlot second{630, 700, 1}; TimeSlot other_day{630, 700, 2};
    REQUIRE(first.valid()); REQUIRE(first.overlaps(second)); REQUIRE(!first.overlaps(other_day));
    REQUIRE((!TimeSlot{20, 10, 1}.valid()));
    Schedule schedule; schedule.day = 1; schedule.max_sessions = 2;
    schedule.add_session({1, "Бокс", 600, 60, 10});
    REQUIRE_EQ(schedule.find_session(1).title, "Бокс"); REQUIRE(schedule.has_conflict(second));
    REQUIRE(!schedule.has_conflict(TimeSlot{700, 750, 1}));
    REQUIRE_THROW(schedule.find_session(9), BookingNotFoundException);
    REQUIRE_THROW(schedule.add_session({1, "Дубль", 800, 30, 2}), ValidationException);
    schedule.add_session({2, "Плавание", 800, 30, 2});
    REQUIRE_THROW(schedule.add_session({3, "Третья", 900, 30, 2}), ResourceUnavailableException);
}

TEST(facility_and_hall_behaviour) {
    Facility facility{"Кардио", 1, 0, false}; facility.admit(); REQUIRE_NEAR(facility.utilization_percent(), 100.0, 0.001);
    REQUIRE_THROW(facility.admit(), ResourceUnavailableException); facility.release();
    REQUIRE_THROW(facility.release(), ValidationException);
    Facility closed{"Зал", 5, 0, true}; REQUIRE_THROW(closed.admit(), ResourceUnavailableException);
    Sport basketball{"Баскетбол", 2, 5};
    GymHall hall{"Большой", &basketball, 20};
    REQUIRE(hall.supports(basketball)); hall.reserve(); REQUIRE(hall.reserved);
    REQUIRE_THROW(hall.reserve(), ResourceUnavailableException); hall.release();
    REQUIRE_THROW(hall.release(), ValidationException);
}

TEST(locker_behaviour) {
Member member{4, "Алексей", "locker@example.org"};
    Locker locker{12, false, nullptr}; locker.assign(member); REQUIRE(locker.member == &member);
    REQUIRE_THROW(locker.assign(member), ResourceUnavailableException); locker.release(); REQUIRE(!locker.occupied);
    REQUIRE_THROW(locker.release(), ValidationException);
    LockerAssignment assignment{&locker, &member, true}; locker.assign(member); REQUIRE(assignment.belongs_to(member)); assignment.terminate();
    REQUIRE(!assignment.belongs_to(member));
}

TEST(equipment_and_maintenance_behaviour) {
Equipment equipment{"Мяч", 2, 1}; equipment.borrow(); REQUIRE_EQ(equipment.available_units, 0);
    REQUIRE_THROW(equipment.borrow(), EquipmentUnavailableException); equipment.give_back(); equipment.give_back();
    REQUIRE_THROW(equipment.give_back(), ValidationException);
    Member author{3, "Техник", "tech@example.org"};
    Equipment treadmill{"Велотренажёр", 1, 1};
    MaintenanceRecord record{&treadmill, "Шум", 2, false, &author};
    REQUIRE(record.overdue(5, 2)); REQUIRE(record.author == &author); REQUIRE(record.equipment == &treadmill);
    record.resolve(); REQUIRE(!record.overdue(10, 2));
}

TEST(supplier_and_purchase_order_behaviour) {
Supplier supplier{"Поставщик", 0.0, 0}; REQUIRE(!supplier.reliable()); supplier.rate(5.0);
    REQUIRE(supplier.reliable()); supplier.rate(3.0); REQUIRE_NEAR(supplier.rating, 4.0, 0.001);
    REQUIRE_THROW(supplier.rate(6.0), ValidationException);
    PurchaseOrder order{1, 1000.0, false, false, &supplier}; order.approve(); REQUIRE(order.approved); order.mark_received(); REQUIRE(order.received);
    REQUIRE_THROW(order.mark_received(), ValidationException);
    PurchaseOrder invalid{2, 0.0, false, false, &supplier}; REQUIRE_THROW(invalid.approve(), ValidationException);
    PurchaseOrder unlinked{3, 100.0, false, false, nullptr}; REQUIRE_THROW(unlinked.approve(), ValidationException);
}

TEST(team_athlete_and_coach_behaviour) {
Athlete athlete{10, "Иван", 20, 0.0, true};
    Athlete other{11, "Пётр", 21, 0.0, true};
    Sport basketball{"Баскетбол", 1, 5};
    Team team{"Орлы", &basketball, 1}; team.add_athlete(athlete); REQUIRE_EQ(team.athletes.size(), 1U);
    REQUIRE_EQ(team.athletes.front(), &athlete);
    REQUIRE_THROW(team.add_athlete(athlete), ValidationException); REQUIRE_THROW(team.add_athlete(other), ValidationException);
    team.remove_athlete(athlete); REQUIRE_THROW(team.remove_athlete(athlete), MemberNotFoundException);
    Athlete invalid_athlete{}; REQUIRE_THROW(team.add_athlete(invalid_athlete), ValidationException);
    athlete.record_result(5.0); REQUIRE_NEAR(athlete.score, 5.0, 0.001);
    REQUIRE_THROW(athlete.record_result(-1.0), ValidationException); athlete.retire();
    REQUIRE_THROW(athlete.record_result(1.0), ValidationException);
    Sport strength{"Силовая подготовка", 1, 5};
    Coach coach{1, "Тренер", &strength, 1}; coach.assign_athlete(other);
    Athlete third_athlete{12, "Сергей", 23, 0.0, true}; REQUIRE_THROW(coach.assign_athlete(third_athlete), ResourceUnavailableException); coach.release_athlete(other);
    REQUIRE_THROW(coach.release_athlete(other), ValidationException);
}

TEST(referee_sport_and_competition_behaviour) {
Referee referee{"Судья", 2, 0}; REQUIRE(referee.eligible_for(2)); REQUIRE(!referee.eligible_for(3));
    referee.officiate(); REQUIRE_EQ(referee.matches_officiated, 1);
    Sport sport{"Теннис", 2, 4}; REQUIRE(sport.accepts_team_size(3)); REQUIRE(!sport.accepts_team_size(5));
    REQUIRE_EQ(sport.recommended_capacity(2), 8); REQUIRE_EQ(sport.recommended_capacity(0), 0);
    Member one{3, "Участник 3", "u3@example.org"}; Member two{4, "Участник 4", "u4@example.org"};
    Competition competition{"Кубок", 1, true}; competition.register_participant(one);
    REQUIRE_EQ(competition.participants.front(), &one); REQUIRE_THROW(competition.register_participant(two), ResourceUnavailableException);
    Competition duplicate{"Лига", 3, true}; duplicate.register_participant(one);
    REQUIRE_THROW(duplicate.register_participant(one), ValidationException); duplicate.close_registration();
    REQUIRE_THROW(duplicate.register_participant(two), ResourceUnavailableException);
}

TEST(tournament_match_and_score_behaviour) {
Sport football{"Футбол", 1, 11};
    Team home{"Динамо", &football, 11}; Team away{"Спартак", &football, 11}; Team third{"Зенит", &football, 11};
    Tournament tournament{"Кубок", 0, false}; REQUIRE_THROW(tournament.finish(), ValidationException);
    tournament.add_team(home); tournament.add_team(away);
    REQUIRE_EQ(tournament.teams.front(), &home); REQUIRE_THROW(tournament.add_team(home), ValidationException); tournament.finish(); REQUIRE(tournament.finished);
    REQUIRE_THROW(tournament.add_team(third), ValidationException);
    Score score; score.award_home(2); score.award_away(1); REQUIRE_EQ(score.outcome(), "home");
    score.award_away(1); REQUIRE_EQ(score.outcome(), "draw"); REQUIRE_THROW(score.award_home(-1), ValidationException);
    Match unlinked; REQUIRE_THROW(unlinked.winner(), ValidationException);
    Match match{&home, &away}; match.record_result(score); REQUIRE_EQ(match.winner(), "draw"); REQUIRE_THROW(match.record_result(score), ValidationException);
    Match invalid{&home, &home}; REQUIRE_THROW(invalid.record_result(score), ValidationException);
}

TEST(ranking_achievement_and_medal_behaviour) {
Athlete athlete{12, "Иван", 22, 10.0, true};
    Athlete second_athlete{13, "Пётр", 23, 0.0, true};
    Ranking ranking; ranking.add_points(athlete, 2); ranking.add_points(second_athlete, 5); ranking.add_points(athlete, 4);
    REQUIRE_EQ(ranking.points.front().first, &athlete);
    REQUIRE_EQ(ranking.rank_of(athlete), 1); REQUIRE_EQ(ranking.rank_of(second_athlete), 2);
    Athlete missing_athlete{14, "Нет в рейтинге", 24, 0.0, true};
    REQUIRE_EQ(ranking.rank_of(missing_athlete), 0);
    REQUIRE_THROW(ranking.add_points(athlete, -1), ValidationException);
    Achievement achievement{"Первый старт", 5, 0, false}; achievement.advance(3); REQUIRE(!achievement.unlocked);
    achievement.advance(2); REQUIRE(achievement.unlocked); achievement.reset(); REQUIRE_EQ(achievement.progress, 0);
    REQUIRE_THROW(achievement.advance(-1), ValidationException);
    Medal medal{"gold", 2020, &athlete}; REQUIRE(medal.valid_year(2026)); REQUIRE(!medal.valid_year(2019));
    REQUIRE((!Medal{"bronze", 1899, &athlete}.valid_year(2026))); REQUIRE((!Medal{"silver", 2030, &athlete}.valid_year(2026)));
    REQUIRE(medal.label().find("12") != std::string::npos);
    Medal unlinked_medal{"none", 2020, nullptr}; REQUIRE_THROW(unlinked_medal.label(), ValidationException);
}

TEST(event_training_goal_and_metric_behaviour) {
Member participant{2, "Спортсмен", "event@example.org"}; Competition event{"Марафон", 20, true};
    EventRegistration registration{false, false, &participant, &event}; registration.pay(); REQUIRE(registration.paid);
    registration.cancel(); REQUIRE(registration.cancelled); REQUIRE(!registration.paid);
    REQUIRE_THROW(registration.pay(), ValidationException); REQUIRE_THROW(registration.cancel(), ValidationException);
    FitnessMetric distance{"Дистанция", 4.0, "км"};
    TrainingGoal goal{&distance, 10.0, 4.0}; goal.update(8.0); REQUIRE_NEAR(goal.progress_percent(), 80.0, 0.001);
    REQUIRE_NEAR(distance.value, 8.0, 0.001);
    goal.update(12.0); REQUIRE_NEAR(goal.progress_percent(), 100.0, 0.001);
    REQUIRE_THROW(goal.update(1.0), ValidationException); REQUIRE_EQ((TrainingGoal{&distance, 0.0, 2.0}.progress_percent()), 0.0);
    TrainingGoal unlinked_goal{nullptr, 10.0, 0.0}; REQUIRE_THROW(unlinked_goal.update(1.0), ValidationException);
    FitnessMetric metric{"Шаги", 1000.0, "шагов"}; metric.increase(500.0); REQUIRE(metric.reached(1500.0));
    REQUIRE_THROW(metric.increase(-1.0), ValidationException);
}

TEST(branch_employee_shift_and_payroll_behaviour) {
Branch branch{"Центр", "ул. Спортивная"};
    Sport fitness{"Фитнес", 1, 20};
    branch.add_hall({"Зал 1", &fitness, 10});
    REQUIRE(branch.has_hall("Зал 1")); REQUIRE(!branch.has_hall("Зал 2"));
    REQUIRE_THROW(branch.add_hall({"Зал 1", &fitness, 5}), ValidationException);
    REQUIRE_THROW(branch.add_hall({"", &fitness, 5}), ValidationException);
    Employee employee{"Мария", "Администратор", 500.0, 0.0, &branch}; employee.log_hours(8.0);
    REQUIRE_NEAR(employee.salary(), 4000.0, 0.001); REQUIRE_THROW(employee.log_hours(0.0), ValidationException);
    Shift shift{600, 0, false, &employee}; REQUIRE_EQ(shift.duration(), 0); shift.close(1080); REQUIRE_EQ(shift.duration(), 480);
    REQUIRE_THROW(shift.close(1100), ValidationException);
    Shift invalid{700, 0, false, &employee}; REQUIRE_THROW(invalid.close(699), ValidationException);
    Payroll payroll{10000.0, 13.0, false, &employee}; REQUIRE_NEAR(payroll.net_amount(), 8700.0, 0.001); payroll.settle();
    REQUIRE(payroll.paid); REQUIRE_THROW(payroll.settle(), ValidationException);
    Payroll bad{100.0, 120.0, false, &employee}; REQUIRE_THROW(bad.net_amount(), ValidationException);
    Payroll zero{0.0, 10.0, false, &employee}; REQUIRE_THROW(zero.settle(), ValidationException);
}

TEST(feedback_complaint_notification_behaviour) {
Member member{1, "Пользователь", "feedback@example.org"};
    Feedback feedback{5, "Отлично", &member}; REQUIRE(feedback.positive());
    feedback.revise(3, "Нормально"); REQUIRE(!feedback.positive());
    REQUIRE_THROW(feedback.revise(6, "Плохо"), ValidationException);
    REQUIRE_THROW(feedback.revise(4, ""), ValidationException);
    Complaint complaint{1, &member, "Сломан душ", false}; REQUIRE(complaint.needs_attention());
    complaint.resolve(); REQUIRE(!complaint.needs_attention());
    Notification notification{"Тренировка перенесена", false, &member}; REQUIRE(notification.unseen());
    notification.mark_read(); REQUIRE(!notification.unseen());
}

TEST(access_card_gate_and_checkin_behaviour) {
Member member{10, "Входящий", "gate@example.org"}; Member stranger{11, "Чужой", "other@example.org"};
    AccessCard card{"CARD-1", true, &member}; REQUIRE(card.authorizes(member)); REQUIRE(!card.authorizes(stranger));
    EntryGate gate{"Главный вход", true, 0}; gate.authorized_cards.push_back(&card);
    REQUIRE(gate.admit(card, member)); REQUIRE_EQ(gate.successful_passes, 1);
    card.disable(); REQUIRE(!gate.admit(card, member)); gate.open = false; card.enable(); REQUIRE(!gate.admit(card, member));
    gate.open_gate(); REQUIRE(gate.admit(card, member)); REQUIRE(!gate.admit(card, stranger));
    CheckIn checkin{&member, 3, 600}; REQUIRE(checkin.within_hours(540, 1200)); REQUIRE(!checkin.within_hours(700, 800));
    REQUIRE(checkin.same_day(3)); REQUIRE(!checkin.same_day(4));
}

TEST(waitlist_and_cancellation_policy_behaviour) {
TrainingSession session{1, "Ожидающая тренировка", 600, 60, 1};
    Waitlist waitlist{&session}; REQUIRE_THROW(waitlist.next_member(), BookingNotFoundException);
    Member member{5, "Ожидающий", "wait@example.org"}; Member next{6, "Следующий", "next@example.org"};
    waitlist.join(member); REQUIRE_THROW(waitlist.join(member), ValidationException);
    REQUIRE_EQ(&waitlist.next_member(), &member); waitlist.join(next); REQUIRE_EQ(&waitlist.next_member(), &next); Member invalid_waitlist_member{}; REQUIRE_THROW(waitlist.join(invalid_waitlist_member), ValidationException);
    CancellationPolicy policy{60, 50.0}; REQUIRE(policy.may_cancel(60)); REQUIRE_NEAR(policy.fee(100.0, 60), 0.0, 0.001);
    REQUIRE(!policy.may_cancel(30)); REQUIRE_NEAR(policy.fee(100.0, 30), 50.0, 0.001);
    REQUIRE_THROW(policy.fee(-1.0, 1), ValidationException);
}

TEST(loyalty_coupon_revenue_and_capacity_behaviour) {
Member member{1, "Лояльный", "loyal@example.org"}; LoyaltyAccount account{&member, 10, 10};
    account.earn(5); REQUIRE_EQ(account.points, 15); REQUIRE_EQ(member.loyalty_points, 5); account.redeem(5); REQUIRE_EQ(account.points, 10);
    REQUIRE_THROW(account.redeem(20), InsufficientBalanceException); REQUIRE_THROW(account.earn(0), ValidationException);
    Coupon coupon{"NEW", 20.0, 1}; REQUIRE_NEAR(coupon.apply(100.0), 80.0, 0.001); coupon.consume();
    REQUIRE_THROW(coupon.consume(), ValidationException); REQUIRE_THROW((Coupon{"BAD", 101.0, 1}.apply(100.0)), ValidationException);
    Payment payment{1, &member, 100.0}; payment.mark_paid(); Payment other{2, &member, 300.0}; other.mark_paid();
    RevenueReport report; report.transactions = {&payment, &other}; REQUIRE_NEAR(report.total(), 400.0, 0.001);
    REQUIRE_NEAR(report.average_payment(), 200.0, 0.001); REQUIRE_EQ(RevenueReport{}.average_payment(), 0.0);
    Facility facility{"Кардио", 10, 7, false}; CapacityReport capacity{&facility};
    REQUIRE_NEAR(capacity.utilization(), 70.0, 0.001); REQUIRE_EQ(capacity.available_places(), 3);
    Facility zero{"Нулевой", 0, 0, false}; REQUIRE_EQ((CapacityReport{&zero}.utilization()), 0.0);
    Facility overfilled{"Переполнен", 3, 5, false}; REQUIRE_EQ((CapacityReport{&overfilled}.available_places()), 0);
}

TEST(audit_statistics_and_equipment_catalog_behaviour) {
Branch branch{"Филиал", "Адрес"}; Employee employee{"Администратор", "Администратор", 10.0, 0.0, &branch};
    AuditEntry entry{"создал тариф", 10, &employee}; REQUIRE_EQ(entry.describe(), "Администратор: создал тариф"); REQUIRE(entry.newer_than(9)); REQUIRE(!entry.newer_than(10));
    AuditEntry unassigned{"изменил расписание", 11, nullptr}; REQUIRE_THROW(unassigned.describe(), ValidationException);
    Member member{1, "Статистика", "stats@example.org"}; ClubStatistics stats{4, 5, 20, {&member}};
    REQUIRE_NEAR(stats.active_member_percent(), 80.0, 0.001); REQUIRE_NEAR(stats.visits_per_member(), 4.0, 0.001);
    REQUIRE_EQ(ClubStatistics{}.active_member_percent(), 0.0); REQUIRE_EQ(ClubStatistics{}.visits_per_member(), 0.0);
    Equipment dumbbell{"Гантель", 10, 8}; EquipmentCatalog catalog; catalog.add(dumbbell); REQUIRE_EQ(catalog.available_units(), 8);
    REQUIRE_EQ(catalog.items.front(), &dumbbell);
    Equipment duplicate{"Гантель", 1, 1}; REQUIRE_THROW(catalog.add(duplicate), ValidationException);
    Equipment unnamed{"", 1, 1}; REQUIRE_THROW(catalog.add(unnamed), ValidationException);
    EquipmentCatalog full; full.storage_limit = 0; Equipment ball{"Мяч", 1, 1}; REQUIRE_THROW(full.add(ball), ResourceUnavailableException);
}

TEST(service_behaviour) {
Member member{7, "Клиент", "service@example.org"}; Member other{8, "Другой", "other-service@example.org"};
    Schedule schedule; schedule.add_session({1, "Функциональная", 600, 60, 2});
    ScheduleService schedule_service{schedule, 4, 1};
    Reservation reservation = schedule_service.reserve(member, 1); REQUIRE_EQ(reservation.id, 4);
    REQUIRE_EQ(schedule.sessions.front().participants.size(), 1U); REQUIRE_EQ(schedule.sessions.front().participants.front(), &member);
    REQUIRE_EQ(reservation.member, &member); REQUIRE_EQ(reservation.session, &schedule.sessions.front());
    schedule_service.cancel(reservation); REQUIRE_EQ(schedule.sessions.front().participants.size(), 0U);
    REQUIRE_THROW(schedule_service.cancel(reservation), BookingNotFoundException);
    Reservation unlinked_reservation;
    REQUIRE_THROW(schedule_service.cancel(unlinked_reservation), BookingNotFoundException);
    REQUIRE_THROW(schedule_service.reserve(member, 2), BookingNotFoundException);
    MembershipService memberships; auto& membership = memberships.create(member, {"Базовый", 900.0, 30, 8}, 5);
    REQUIRE_EQ(membership.id, 1); REQUIRE_EQ(membership.member, &member); REQUIRE(memberships.find_active(member, 6) != nullptr);
    REQUIRE(memberships.find_active(other, 6) == nullptr); REQUIRE(memberships.find_active(member, 50) == nullptr);
    Member invalid_member{}; REQUIRE_THROW(memberships.create(invalid_member, {"bad", 1.0, 10, 1}, 0), ValidationException);
    PaymentService payments; auto& payment = payments.collect(member, 100.0); REQUIRE_EQ(payment.member, &member); REQUIRE_NEAR(payments.revenue(), 100.0, 0.001);
    REQUIRE_THROW(payments.collect(member, 0.0), PaymentFailedException); Member inactive_member{}; REQUIRE_THROW(payments.collect(inactive_member, 10.0), PaymentFailedException);
}

TEST(sports_club_end_to_end_behaviour) {
    SportsClub club("Атлет", 2);
    const int member = club.register_member("Ольга", "olga@example.org");
    REQUIRE_EQ(member, 1); REQUIRE_EQ(club.member_count(), 1);
    REQUIRE_THROW(club.register_member("Другая", "olga@example.org"), DuplicateMemberException);
    REQUIRE_THROW(club.register_member("Плохая", "not-an-email"), ValidationException);
    REQUIRE_THROW(club.deactivate_member(99), MemberNotFoundException);
    club.buy_membership(member, {"Месячный", 1000.0, 30, 5}, 0);
    const int session = club.create_session("Йога", 600, 60, 2); REQUIRE_EQ(club.session_count(), 1); REQUIRE_EQ(club.schedule().sessions.size(), 1U);
    REQUIRE_THROW(club.create_session("", 600, 60, 2), ValidationException);
    REQUIRE_THROW(club.create_session("Ночная", 1430, 20, 2), ValidationException);
    REQUIRE_THROW(club.create_session("Конфликт", 630, 60, 2), ScheduleConflictException);
    auto booking = club.book_session(member, session, 1); REQUIRE_EQ(booking.member->id, member); REQUIRE_EQ(booking.session->id, session);
    for (int index = 0; index < 50; ++index) {
        club.register_member("Дополнительный " + std::to_string(index), "extra" + std::to_string(index) + "@example.org");
    }
    for (int index = 0; index < 5; ++index) {
        club.create_session("Дополнительная " + std::to_string(index), 700 + index * 70, 60, 2);
    }
    REQUIRE_EQ(booking.member->name, "Ольга");
    REQUIRE_EQ(booking.session->title, "Йога");
    REQUIRE_THROW(club.book_session(999, session, 1), MemberNotFoundException);
    REQUIRE_THROW(club.book_session(member, session, 31), MembershipExpiredException);
    club.cancel_booking(booking); REQUIRE_EQ(booking.state, "cancelled");
    const auto payment = club.collect_payment(member, 500.0); REQUIRE(payment.is_successful()); REQUIRE_NEAR(club.revenue(), 500.0, 0.001);
    REQUIRE_THROW(club.collect_payment(999, 20.0), MemberNotFoundException);
    const auto checkin = club.check_in(member, 1, 650); REQUIRE_EQ(checkin.member->id, member);
    club.check_out(); REQUIRE(club.report().find("Атлет") != std::string::npos);
    REQUIRE_THROW(club.check_out(), ValidationException);
    REQUIRE_THROW(club.check_in(member, 1, 1440), ValidationException);
    club.deactivate_member(member); REQUIRE(!club.members().front().active);
    REQUIRE_THROW(club.book_session(member, session, 1), ValidationException);
    REQUIRE_THROW(club.check_in(member, 1, 650), ValidationException);
    REQUIRE_THROW(club.buy_membership(999, {"Тест", 1.0, 2, 1}, 0), MemberNotFoundException);
    REQUIRE_THROW(club.buy_membership(member, {"bad", 1.0, 2, 1}, 0), ValidationException);
    REQUIRE_THROW(SportsClub("", 2), ValidationException);
    REQUIRE_THROW(SportsClub("Плохой клуб", 0), ValidationException);
}


TEST(direct_associations_are_live_objects) {
    Member member{1, "До изменения", "live@example.org"};
    TrainingSession session{9, "Связанный урок", 600, 60, 5};
    session.enroll(member);
    Reservation reservation{1, &member, &session, "confirmed"};
    Payment payment{1, &member, 250.0}; payment.mark_paid();
    member.name = "После изменения";
    REQUIRE_EQ(reservation.member->name, "После изменения");
    REQUIRE_EQ(payment.member->name, "После изменения");
    REQUIRE_EQ(session.participants.front()->name, "После изменения");
}

}  // namespace

int main() {
    int passed = 0;
    int failed = 0;
    for (const auto& test : registry()) {
        try {
            test.second();
            ++passed;
            std::cout << "[  OK  ] " << test.first << '\n';
        } catch (const std::exception& error) {
            ++failed;
            std::cerr << "[ FAIL ] " << test.first << ": " << error.what() << '\n';
        }
    }
    std::cout << "\nИтого: " << passed << " успешно, " << failed << " с ошибками.\n";
    return failed == 0 ? 0 : 1;
}
