extends LSLOutput

func _ready() -> void:
	initialize_outlet()

# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(_delta: float) -> void:
	if Input.is_action_pressed("a"):
		var test = PackedStringArray()
		test.append("1:[0.57 0.32 0.24 0.1114]")
		send_sample(test)
