from PIL import Image

def generate_mem(input_image_path, output_mem_path):
    try:
        src_img = Image.open(input_image_path).convert("RGB")
    except Exception as e:
        print(f"cannot open: {e}")
        return

    canvas_width = 256
    canvas_height = 256
    canvas = Image.new("RGB", (canvas_width, canvas_height), (0, 0, 0))

    canvas.paste(src_img, (0, 0))

    print(f"Generating {output_mem_path} ...")
    with open(output_mem_path, 'w') as f:
        pixels = canvas.load()
        for y in range(canvas_height):
            for x in range(canvas_width):
                r, g, b = pixels[x, y]
                hex_val = "{:02X}{:02X}{:02X}".format(r, g, b)
                f.write(f"{hex_val}\n")
    
    print("Done! Total lines:", canvas_width * canvas_height)

if __name__ == "__main__":
    generate_mem("steve_skin.png", "texture.mem")