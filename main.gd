extends Node2D

const ROUND_LENGTH := 30.0
const TARGET_RADIUS := 38.0

var rng := RandomNumberGenerator.new()
var score := 0
var best_score := 0
var time_left := ROUND_LENGTH
var running := true
var pulse := 0.0
var target_position := Vector2(240.0, 470.0)

func _ready() -> void:
	rng.randomize()
	var save := ConfigFile.new()
	if save.load("user://tap_star.cfg") == OK:
		best_score = int(save.get_value("scores", "best", 0))
	_move_target()

func _process(delta: float) -> void:
	pulse += delta
	if running:
		time_left = maxf(0.0, time_left - delta)
		if time_left <= 0.0:
			_finish_round()
	queue_redraw()

func _input(event: InputEvent) -> void:
	if event is InputEventScreenTouch and event.pressed:
		_handle_tap(event.position)
	elif event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		_handle_tap(event.position)

func _handle_tap(position: Vector2) -> void:
	if not running:
		_start_round()
		return
	if position.distance_to(target_position) <= TARGET_RADIUS + 16.0:
		score += 1
		_move_target()

func _move_target() -> void:
	var bounds := get_viewport_rect().size
	target_position = Vector2(
		rng.randf_range(66.0, maxf(66.0, bounds.x - 66.0)),
		rng.randf_range(330.0, maxf(330.0, bounds.y - 165.0))
	)

func _start_round() -> void:
	score = 0
	time_left = ROUND_LENGTH
	running = true
	_move_target()

func _finish_round() -> void:
	running = false
	if score > best_score:
		best_score = score
		var save := ConfigFile.new()
		save.set_value("scores", "best", best_score)
		save.save("user://tap_star.cfg")

func _draw() -> void:
	var size := get_viewport_rect().size
	draw_rect(Rect2(Vector2.ZERO, size), Color("#090d1c"))

	# Quiet decorative stars.
	for i in range(24):
		var x := fposmod(float(i * 83 + 29), size.x)
		var y := fposmod(float(i * 137 + 61), size.y)
		draw_circle(Vector2(x, y), 1.3, Color(0.55, 0.68, 1.0, 0.32))

	var font := ThemeDB.fallback_font
	if font == null:
		return

	draw_string(font, Vector2(size.x * 0.5, 100), "TAP THE STAR", HORIZONTAL_ALIGNMENT_CENTER, -1, 29, Color("#f4f6ff"))
	draw_string(font, Vector2(size.x * 0.5, 154), "30-SECOND REFLEX CHALLENGE", HORIZONTAL_ALIGNMENT_CENTER, -1, 11, Color("#8792b4"))

	draw_string(font, Vector2(34, 218), "SCORE", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color("#8d9abb"))
	draw_string(font, Vector2(34, 270), str(score), HORIZONTAL_ALIGNMENT_LEFT, -1, 42, Color("#ffffff"))
	draw_string(font, Vector2(size.x - 34, 218), "TIME", HORIZONTAL_ALIGNMENT_RIGHT, -1, 12, Color("#8d9abb"))
	var timer_color := Color("#ffcf70") if time_left <= 10.0 else Color("#ffffff")
	draw_string(font, Vector2(size.x - 34, 270), str(int(ceil(time_left))), HORIZONTAL_ALIGNMENT_RIGHT, -1, 42, timer_color)
	draw_string(font, Vector2(size.x * 0.5, 310), "BEST  " + str(best_score), HORIZONTAL_ALIGNMENT_CENTER, -1, 14, Color("#aab6d8"))

	# Glowing target and a ten-point star.
	var glow := 1.0 + sin(pulse * 4.0) * 0.08
	draw_circle(target_position, TARGET_RADIUS * 1.55 * glow, Color(1.0, 0.72, 0.25, 0.10))
	draw_circle(target_position, TARGET_RADIUS * 1.18 * glow, Color(1.0, 0.72, 0.25, 0.18))
	var points := PackedVector2Array()
	for i in range(10):
		var angle := -PI * 0.5 + float(i) * PI / 5.0
		var radius := TARGET_RADIUS if i % 2 == 0 else TARGET_RADIUS * 0.46
		points.append(target_position + Vector2(cos(angle), sin(angle)) * radius * glow)
	draw_colored_polygon(points, Color("#ffc857"))
	draw_circle(target_position, 5.0, Color("#fff5d6"))

	draw_string(font, Vector2(size.x * 0.5, size.y - 78), "TAP THE GLOWING STAR", HORIZONTAL_ALIGNMENT_CENTER, -1, 14, Color("#c2cbea"))
	draw_string(font, Vector2(size.x * 0.5, size.y - 45), "No ads  •  No internet needed", HORIZONTAL_ALIGNMENT_CENTER, -1, 11, Color("#687596"))

	if not running:
		draw_rect(Rect2(Vector2.ZERO, size), Color(0.02, 0.03, 0.08, 0.82))
		draw_string(font, Vector2(size.x * 0.5, size.y * 0.43), "TIME'S UP", HORIZONTAL_ALIGNMENT_CENTER, -1, 34, Color("#ffffff"))
		draw_string(font, Vector2(size.x * 0.5, size.y * 0.43 + 48), "You scored " + str(score), HORIZONTAL_ALIGNMENT_CENTER, -1, 18, Color("#ffc857"))
		draw_string(font, Vector2(size.x * 0.5, size.y * 0.43 + 112), "TAP ANYWHERE TO PLAY AGAIN", HORIZONTAL_ALIGNMENT_CENTER, -1, 13, Color("#c2cbea"))
