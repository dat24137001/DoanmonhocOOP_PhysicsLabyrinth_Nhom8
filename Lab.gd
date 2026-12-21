extends Control

@onready var menu = $Menu
@onready var quiz = $Quiz
var deck: Array = []
var index := 0
var score := 0
var answered := false
var pid := -1
const INTRO_SECONDS := 3.2
var intro_time := 0.0
var intro_active := true

# Moi dong gom chu de, de bai, bon lua chon, chi so dung, cong thuc va loi giai.
func valid_row(row: PackedStringArray) -> bool:
	if row.size() != 9 or not row[6].is_valid_int():
		return false
	# Kiem tra ca cong thuc va loi giai. Bo khoang trang khi so sanh dap an.
	var choices: Array[String] = []
	for i in range(row.size()):
		var field := row[i].strip_edges()
		if field.is_empty():
			return false
		if i >= 2 and i <= 5:
			if field in choices:
				return false
			choices.append(field)
	return int(row[6]) >= 0 and int(row[6]) < 4

# Chi nap cau hoi hop le truoc khi noi tin hieu cho bon nut tra loi.
func _ready():
	menu.hide()
	$Preview.hide()
	style_buttons()
	menu.visibility_changed.connect(queue_redraw)
	var file := FileAccess.open("res://questions.txt", FileAccess.READ)
	if file:
		while not file.eof_reached():
			var row := file.get_line().split("\t")
			if valid_row(row):
				deck.append(row)
	$Menu/Practice.disabled = deck.is_empty()
	if deck.is_empty():
		$Menu/Status.text = "No valid practice questions. Check questions.txt."
	$Menu/Practice.pressed.connect(begin)
	$Menu/Play.pressed.connect(play_game)
	$Quiz/Back.pressed.connect(home)
	$Quiz/Next.pressed.connect(advance)
	for i in range(4):
		$Quiz/Options.get_child(i).pressed.connect(answer.bind(i))

# Bat dau luot luyen moi tu cau dau, tron thu tu va dat diem ve 0.
func begin():
	if deck.is_empty():
		return
	# Xoa thong bao cu khi bat dau mot luot khac.
	$Menu/Status.text = ""
	deck.shuffle()
	index = 0
	score = 0
	menu.hide()
	$Preview.hide()
	quiz.show()
	show_question()

# Xoa mau va ket qua cua cau truoc roi hien du bon lua chon.
func show_question():
	var row = deck[index]
	answered = false
	$Quiz/Topic.text = "%s    /    %d · %d" % [row[0], index + 1, deck.size()]
	$Quiz/Prompt.text = row[1]
	for i in range(4):
		var button = $Quiz/Options.get_child(i)
		button.remove_theme_color_override("font_disabled_color")
		button.text = "[%d]   %s.   %s" % [i + 1, char(65 + i), row[i + 2]]
		button.disabled = false
	$Quiz/Feedback.text = ""
	$Quiz/Next.disabled = true
	$Quiz/Next.text = "Finish" if index + 1 == deck.size() else "Next question"

# Moi cau chi duoc cham mot lan, ke ca khi nguoi choi bam lien tiep.
func answer(choice: int):
	if not quiz.visible or answered or choice < 0 or choice >= 4:
		return
	answered = true
	var row = deck[index]
	var correct := int(row[6])
	if choice == correct:
		score += 1
	for button in $Quiz/Options.get_children():
		button.disabled = true
	var correct_button = $Quiz/Options.get_child(correct)
	correct_button.add_theme_color_override("font_disabled_color", Color("#83f1c5"))
	correct_button.text = "✓  " + correct_button.text
	if choice != correct:
		var picked_button = $Quiz/Options.get_child(choice)
		picked_button.add_theme_color_override("font_disabled_color", Color("#ffadb7"))
		picked_button.text = "×  " + picked_button.text
	var verdict := "Correct" if choice == correct else "Answer: %s" % row[correct + 2]
	$Quiz/Feedback.text = "%s   ·   Score %d/%d\n%s   ·   %s" % [verdict, score, index + 1, row[7], row[8]]
	$Quiz/Next.disabled = false

# Sau cau cuoi, dua nguoi choi ve menu va hien tong diem.
func advance():
	if not quiz.visible or not answered:
		return
	index += 1
	if index == deck.size():
		home()
		$Menu/Status.text = "Practice complete   ·   %d / %d" % [score, deck.size()]
	else:
		show_question()

# Quay lai menu; lan luyen sau se khoi tao lai diem va thu tu.
func home():
	# advance() chi gan diem tong ket sau khi da tra ve menu.
	$Menu/Status.text = "Game running in its own window." if pid > 0 else ""
	quiz.hide()
	menu.show()
	$Preview.show()

# Uu tien ban vua bien dich trong build; neu chua co thi mo ban Windows di kem.
func play_game():
	if OS.get_name() != "Windows":
		$Menu/Status.text = "Escape Protocol requires Windows x64. Practice is available here."
		return
	var folder := ProjectSettings.globalize_path("res://Game")
	var exe := folder.path_join("build/PhysicsLabyrinth.exe")
	if not FileAccess.file_exists(exe):
		exe = folder.path_join("PhysicsLabyrinth.exe")
		if not FileAccess.file_exists(exe) or not FileAccess.file_exists(folder.path_join("raylib.dll")):
			$Menu/Status.text = "Missing game files. Extract the full ZIP, including Game and raylib.dll."
			return
	pid = OS.create_process(exe, PackedStringArray(["--fullscreen", "--from-godot"]))
	$Menu/Play.disabled = pid > 0
	$Menu/Status.text = "Game running in its own window." if pid > 0 else "Could not start the game. Check the EXE and DLL."

# Mo lai nut Play sau khi tien trinh me cung ket thuc.
func _process(delta):
	if intro_active:
		intro_time += delta
		if intro_time >= INTRO_SECONDS:
			finish_intro()
		queue_redraw()
		return
	if pid > 0 and not OS.is_process_running(pid):
		pid = -1
		$Menu/Play.disabled = false
		if $Menu/Status.text == "Game running in its own window.":
			$Menu/Status.text = ""

# Chi chay luc khoi dong, khong lap lai khi tro ve tu game hoac phan luyen tap.
func finish_intro():
	intro_active = false
	menu.show()
	$Preview.show()
	queue_redraw()

# Chuyen che do cua so va chan Alt+Enter kich hoat nut dang duoc chon.
func _input(event):
	if event is InputEventKey and event.pressed and not event.echo:
		if intro_active and event.keycode == KEY_SPACE:
			finish_intro()
			get_viewport().set_input_as_handled()
			return
		if event.keycode == KEY_F11 or (event.keycode == KEY_ENTER and event.alt_pressed):
			var window := get_window()
			var full := window.mode == Window.MODE_FULLSCREEN or window.mode == Window.MODE_EXCLUSIVE_FULLSCREEN
			window.mode = Window.MODE_WINDOWED if full else Window.MODE_FULLSCREEN
			get_viewport().set_input_as_handled()
			return

	# Chan phim truoc khi Button nhan Enter tu dong, tranh nhay hai cau khi giu phim.
	if not (event is InputEventKey) or not event.pressed or not quiz.visible or intro_active:
		return
	if event.alt_pressed or event.ctrl_pressed or event.meta_pressed:
		return
	var key := int(event.keycode)
	var choice := -1
	if key >= KEY_1 and key <= KEY_4:
		choice = key - KEY_1
	elif key >= KEY_KP_1 and key <= KEY_KP_4:
		choice = key - KEY_KP_1
	elif key not in [KEY_ENTER, KEY_KP_ENTER, KEY_SPACE, KEY_ESCAPE]:
		return
	get_viewport().set_input_as_handled()
	if event.echo:
		return
	if choice >= 0:
		answer(choice)
	elif key == KEY_ESCAPE:
		home()
	else:
		advance()

# Dung mot kieu nut cho ca menu va quiz. Nut mo me cung co mau rieng.
func style_buttons():
	var buttons = [$Menu/Play, $Menu/Practice, $Quiz/Next, $Quiz/Back]
	buttons.append_array($Quiz/Options.get_children())
	for button in buttons:
		var main_button = button == $Menu/Play
		for mode in ["normal", "hover", "pressed", "disabled"]:
			var box := StyleBoxFlat.new()
			box.set_corner_radius_all(9)
			box.set_border_width_all(1)
			box.border_color = Color("#3b6782")
			box.bg_color = Color("#142d46")
			if main_button:
				box.border_color = Color("#79fae0")
				box.bg_color = Color("#59e3ce")
			if mode == "hover" or mode == "pressed":
				box.bg_color = Color("#86ffe5") if main_button else Color("#214a64")
				box.border_color = Color("#68efdb")
			if mode == "disabled":
				box.bg_color = Color("#132138")
				box.border_color = Color("#33465b")
			button.add_theme_stylebox_override(mode, box)
		if main_button:
			for mode in ["font_color", "font_hover_color", "font_pressed_color"]:
				button.add_theme_color_override(mode, Color("#0a2130"))

# Vo do thi va khung xem truoc deu ve bang toa do goc 1024 x 640.
# Chi ve phim tat khi menu dang hien, tranh che noi dung luyen tap.
func _draw():
	var mint := Color("#59efd0")
	var violet := Color("#b4a4ff")
	var muted := Color("#afc5d8")
	var font := get_theme_default_font()
	for i in range(0, 1025, 40):
		draw_line(Vector2(i, 0), Vector2(i, 640), Color("#152634"))
	for i in range(0, 641, 40):
		draw_line(Vector2(0, i), Vector2(1024, i), Color("#152634"))
	draw_rect(Rect2(0, 0, 512, 4), mint)
	draw_rect(Rect2(512, 0, 512, 4), violet)
	if intro_active:
		draw_intro()
		return
	if not menu.visible:
		return
	draw_rect(Rect2(435, 122, 547, 335), Color("#132539"))
	draw_rect(Rect2(435, 122, 547, 335), Color("#405877"), false, 1)
	draw_rect(Rect2(435, 122, 92, 3), violet)
	draw_rect(Rect2(889, 454, 93, 3), mint)
	draw_string(font, Vector2(436, 101), "SECTOR   03     /     THE PORTAL MAZE", HORIZONTAL_ALIGNMENT_LEFT, -1, 15, violet)
	draw_string(font, Vector2(854, 101), "PORTAL A–B", HORIZONTAL_ALIGNMENT_LEFT, -1, 15, mint)
	draw_line(Vector2(44, 559), Vector2(980, 559), Color("#365268"), 1)
	draw_string(font, Vector2(44, 599), "IN GAME", HORIZONTAL_ALIGNMENT_LEFT, -1, 16, muted)
	var labels := ["L    Physics Lab", "C    Creator", "P    Replay", "F11    Full screen"]
	for i in range(labels.size()):
		draw_string(font, Vector2(192 + 202 * i, 599), labels[i], HORIZONTAL_ALIGNMENT_LEFT, -1, 16, mint if i % 2 == 0 else violet)

# Dung chung anh voi ban C++. Cat deu hai ben de giu nguyen ti le robot.
const COVER := preload("res://portal.png")

func draw_intro():
	var mint := Color("#63ffe0")
	var gold := Color("#ffc471")
	var light := Color("#eff8fa")
	var font := get_theme_default_font()
	var t := intro_time
	var progress := minf(t / (INTRO_SECONDS - 0.2), 1.0)
	var zoom := 1.0 + 0.055 * (1.0-progress) * (1.0-progress)
	var extent := COVER.get_size() * (640.0 / COVER.get_height()) * zoom
	draw_texture_rect(COVER, Rect2(Vector2(512,320) - extent/2, extent), false)
	# Lam toi phia co chu va tao tia sang bay tu tam cong ra ngoai.
	for i in range(64):
		draw_rect(Rect2(i*8,0,8,640),Color(0.01,0.04,0.1,0.78*(1.0-i/64.0)))
	for i in range(80):
		var angle := i*2.4 + t*0.095
		var f := fposmod(t*(0.45 + 0.09*(i%5)) + i*0.618, 1.0)
		var direction := Vector2.from_angle(angle)
		var pos := Vector2(750,280) + direction * (179.0 + 270.0*f*f)
		var tint := gold if i % 4 == 0 else mint
		draw_line(pos, pos-direction*25*f, Color(tint,sin(PI*f)), 1.6, true)
	var x := 57.0 - 30.0*pow(1-progress,3)
	draw_string(font,Vector2(x,161),"E S C A P E    P R O T O C O L",HORIZONTAL_ALIGNMENT_LEFT,-1,16,mint)
	for i in range(2):
		var title := "Physics" if i == 0 else "Labyrinth"
		draw_string(font,Vector2(x-3,238+i*75),title,HORIZONTAL_ALIGNMENT_LEFT,-1,71,light if i==0 else mint)
	# Thanh phan tram do thoi luong doan mo dau, khong do toc do doc o dia.
	draw_rect(Rect2(57,411,314,5),Color("#284457"))
	draw_rect(Rect2(57,411,314*progress,5),mint)
	var tip := Vector2(57+314*progress,413.5)
	for radius in range(15,4,-2):
		draw_circle(tip,radius,Color(mint,0.09))
	draw_circle(tip,4,light)
	var status := "Scanning the maze" if progress < 0.36 else "Linking portals"
	draw_string(font,Vector2(57,443),status if progress<0.75 else "Portal ready",HORIZONTAL_ALIGNMENT_LEFT,-1,16,light)
	draw_string(font,Vector2(57,443),"%d%%" % int(progress*100),HORIZONTAL_ALIGNMENT_RIGHT,314,16,mint)
	draw_string(font,Vector2(57,582),"SPACE   /   Skip intro",HORIZONTAL_ALIGNMENT_LEFT,-1,15,Color("#c2d8ea"))
	if t < 0.2:
		draw_rect(Rect2(0,0,1024,640),Color(0,0,0,1-t*5))
