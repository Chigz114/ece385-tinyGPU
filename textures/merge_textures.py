from PIL import Image

def merge_textures(terrain_path, steve_path, output_image_path, output_mem_path):
    """
    Merge terrain (256x256) and steve (64x64) textures.
    Steve is placed at the bottom-right corner (192, 192) of the terrain.
    Transparent pixels in steve should not overwrite terrain.
    """
    try:
        terrain_img = Image.open(terrain_path).convert("RGBA")
        steve_img = Image.open(steve_path).convert("RGBA")
    except Exception as e:
        print(f"Cannot open image: {e}")
        return

    # Verify dimensions
    if terrain_img.size != (256, 256):
        print(f"Warning: terrain is {terrain_img.size}, expected (256, 256)")
    if steve_img.size != (64, 64):
        print(f"Warning: steve is {steve_img.size}, expected (64, 64)")

    # Create output canvas (copy of terrain) and keep alpha
    merged = terrain_img.copy()

    # Paste steve at bottom-right corner (192, 192) using alpha as mask
    merged.paste(steve_img, (192, 192), steve_img)

    # Save merged image (retain transparency)
    merged.save(output_image_path)
    print(f"Merged image saved to: {output_image_path}")

    # Generate .mem file (hardware expects RGB)
    print(f"Generating {output_mem_path} ...")
    merged_rgb = merged.convert("RGB")
    with open(output_mem_path, 'w') as f:
        pixels = merged_rgb.load()
        for y in range(256):
            for x in range(256):
                r, g, b = pixels[x, y]
                hex_val = "{:02X}{:02X}{:02X}".format(r, g, b)
                f.write(f"{hex_val}\n")

    print(f"Done! Total lines: {256 * 256}")

if __name__ == "__main__":
    merge_textures(
        "terrain.png",      # 256x256 terrain texture
        "steve_skin.png",   # 64x64 steve skin
        "merged_texture.png",  # Output merged image
        "texture_merged.mem"   # Output mem file (different name)
    )
