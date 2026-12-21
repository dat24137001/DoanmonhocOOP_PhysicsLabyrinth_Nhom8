# Kiem thu tu thu muc co project.godot sau khi Godot da nhap anh.
# godot --headless --script res://Game/tests/test_practice.gd
extends SceneTree

var lab
var errors := 0

func _initialize():
	call_deferred("run_tests")

func check(ok: bool, message: String):
	if not ok:
		push_error(message)
		errors += 1

# Gui ca su kien nhan va nha phim nhu khi dung ban phim.
func press_key(code: int, repeat_key := false):
	var event := InputEventKey.new()
	event.keycode = code
	event.pressed = true
	event.echo = repeat_key
	Input.parse_input_event(event)
	var released := InputEventKey.new()
	released.keycode = code
	Input.parse_input_event(released)
	Input.flush_buffered_events()

func run_tests():
	lab = load("res://Lab.tscn").instantiate()
	root.add_child(lab)
	await process_frame
	press_key(KEY_SPACE)
	check(lab.menu.visible and not lab.intro_active, "Khong bo qua duoc intro")
	var status = lab.get_node("Menu/Status")
	status.text = "Old launch error"
	lab.get_node("Menu/Practice").pressed.emit()
	check(status.text.is_empty() and lab.quiz.visible, "Van con thong bao cu")
	press_key(KEY_ENTER)
	press_key(KEY_SPACE)
	check(lab.index == 0 and not lab.answered, "Tu nhay cau khi chua tra loi")
	var count: int = lab.deck.size()
	check(count == 65, "Sai so cau hoi cua ban phat hanh")
	# Khong de dap an trung, thieu loi giai hoac sai chi so lot vao bo de.
	var row: PackedStringArray = lab.deck[0].duplicate()
	row[2] = " " + row[3] + " "
	check(not lab.valid_row(row), "Chap nhan hai dap an trung")
	row = lab.deck[0].duplicate()
	row[8] = " "
	check(not lab.valid_row(row), "Chap nhan cau thieu loi giai")
	row = lab.deck[0].duplicate()
	row[6] = "4"
	check(not lab.valid_row(row), "Chap nhan chi so vuot qua 3")
	for i in range(count):
		var answer := int(lab.deck[i][6])
		press_key(KEY_1 + answer if i % 2 == 0 else KEY_KP_1 + answer)
		press_key(KEY_1 + (answer + 1) % 4)
		press_key(KEY_SPACE, true)
		check(lab.answered and lab.index == i and lab.score == i + 1, "Cham sai cau %d" % i)
		press_key([KEY_ENTER, KEY_SPACE, KEY_KP_ENTER][i % 3])
	check(lab.menu.visible and status.text.contains("65 / 65"), "Thieu tong diem")
	lab.begin()
	check(lab.score == 0 and status.text.is_empty(), "Khong dat lai diem")
	# TC-PR-06: Vao luot moi, thu Enter, Space, bam dap an hai lan va thoat som.
	for advance in [KEY_ENTER, KEY_SPACE]:
		var current := int(lab.index)
		var correct := int(lab.deck[current][6])
		press_key(KEY_1 + correct)
		press_key(KEY_1 + (correct + 1) % 4)
		check(lab.score == current + 1 and lab.answered, "Cham lai dap an o luot moi")
		press_key(advance)
		check(lab.index == current + 1 and not lab.answered, "Khong sang cau tiep")
	press_key(KEY_ESCAPE)
	check(lab.menu.visible and status.text.is_empty(), "Esc sau luot moi con diem cu")
	lab.begin()
	lab.get_node("Quiz/Options/Choice0").pressed.emit()
	lab.get_node("Quiz/Back").pressed.emit()
	check(lab.menu.visible and status.text.is_empty(), "Nut Back con diem cu")
	lab.begin()
	press_key(KEY_3)
	press_key(KEY_ESCAPE)
	check(lab.menu.visible and not lab.quiz.visible and status.text.is_empty(), "Esc bi loi")
	print("Godot Practice: ", count, " questions, ", errors, " errors")
	quit(0 if errors == 0 else 1)
