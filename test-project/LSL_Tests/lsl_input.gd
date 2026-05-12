extends LSLInput


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(_delta: float) -> void:
	if Input.is_action_just_pressed("x"):
		initialize_inlet_by_type("Test")
	if Input.is_action_just_pressed("c"):
		print(receive_sample())
	if Input.is_action_just_pressed("v"):
		print("markers test")
