#version 430 core

out vec4 FragColor;
in vec2 TexCoords;

uniform int NUM_SPHERES; 
uniform int NUM_PLANES; 
uniform int NUM_LIGHTSOURCES; 
uniform int NUM_FRACTALS; 

uniform vec3 camPos;  
uniform vec3 camDir;
uniform float changePower; 
uniform float aspectRatio; 
uniform int reflectionBounces;

struct Sphere {
	vec3 position; 
	vec3 color; 
	float radius; 
    float reflective; 
};

struct LightSource {
	vec3 position; 
	vec3 color; 
};

struct Plane {
    vec3 position; 
    vec3 dir1;
    vec3 dir2;
    float d1max; 
    float d2max; 
    vec3 color; 
    float reflective; 
};

struct Fractal 
{
    vec3 position; 
    float size; 
    vec3 colorA; 
    vec3 colorB; 
    float reflective; 
    bool juliaSet; 
    vec3 seed; 
};

struct HitInfo {
    float dist;
    vec3 position;
    vec3 normal;
    vec3 color; 
    int fractalIterations; 
    int type; 
    int index; 
    float reflective; 
}; 

struct Ray {
    vec3 position; 
    vec3 direction; 
    vec3 origin;
    float maxDist; 
};  

uniform Sphere spheres[10]; 
uniform LightSource ls[10];
uniform Plane planes[10]; 
uniform Fractal fractals[5]; 

// Taken from assignments. Not much of a clue what it is doing but it is some type of noise :)
float rand(vec2 co) { return fract(sin(dot(co.xy, vec2(12.9898,78.233))) * 43758.5453); }
float dither(vec2 uv) { return (rand(uv)*2.0-1.0) / 256.0; }


// Some math to get the correct direction for a ray 
// depending on the uv-coordinates. 
vec3 getRayDirection(vec2 uv) {
    vec3 forward = normalize(camDir);
    vec3 right = normalize(cross(forward, vec3(0.0, 1.0, 0.0))); 
    vec3 up = normalize(cross(right, forward));

    float fov = 1.0;  // Controls field of view
    return normalize(forward + uv.x * right * fov + uv.y * up * fov);
}


// Signed distance function for the mandelbulb and julia bulb. 
// Source: http://blog.hvidtfeldts.net/index.php/2011/09/distance-estimated-3d-fractals-v-the-mandelbulb-different-de-approximations/
float sdFractal(vec3 position, out int iterations, Fractal fractal)
{
    
    position -= fractal.position;
    position /= fractal.size;

    // Fixed constant C for Julia set
    vec3 c = vec3(sin(changePower * fractal.seed.x), cos(changePower * fractal.seed.y), sin(changePower * fractal.seed.z) * 0.5);

    float power; 
    if (fractal.juliaSet)
        power = max(min(6 + sin(changePower * 0.1), 100), -20); 
    else 
        power = max(min(10.5 + changePower, 100), -20); 
    
    vec3 z = position;
    float dr = 1.0; 
    float r;

    const int maxIter = 30;
    for (iterations = 0; iterations < maxIter; ++iterations)
    {
        r = length(z);
        if (r > 2.0) break;

        // Transforming to polar coordinate. 
        float theta = acos(z.z / r);
        float phi = atan(z.y, z.x);

        // Scale and rotate. 
        float zr = pow(r, power);
        dr = dr * power * (zr / r) + 1.0;
        theta *= power;
        phi *= power;

        // Transferring back to cartesian coordinates. 
        z = zr * vec3(sin(theta) * cos(phi), sin(theta) * sin(phi), cos(theta));

        if (fractal.juliaSet)
            z += c; 
        else
            z += position; 
    }

    return 0.5 * log(r) * r / dr;
}

// For some shapes it won't be as easy to get the normal with math. 
// Therefore it as to be approximated with the function below. 
// Source: https://michaelwalczyk.com/blog-ray-marching.html 
vec3 getNormalMandel(HitInfo hitInfo, Fractal fractal) {
    int i; 
    const float eps = 0.001; 
    
    vec2 e = vec2(eps, 0);
    return normalize(vec3(
        sdFractal(hitInfo.position + e.xyy, i, fractal) - sdFractal(hitInfo.position - e.xyy, i, fractal),
        sdFractal(hitInfo.position + e.yxy, i, fractal) - sdFractal(hitInfo.position - e.yxy, i, fractal),
        sdFractal(hitInfo.position + e.yyx, i, fractal) - sdFractal(hitInfo.position - e.yyx, i, fractal)
    ));
}


// Some basic math to get the closest point from 
// a plane to wherever the ray currently is. 
float sdPlane(Ray ray, Plane plane)
{
    vec3 planeToPoint = ray.position - plane.position; 
    
    float d1 = dot(planeToPoint, plane.dir1);
    float d2 = dot(planeToPoint, plane.dir2);

    d1 = clamp(d1, 0.0, plane.d1max);
    d2 = clamp(d2, 0.0, plane.d2max);

    vec3 closestPoint = plane.position + d1 * plane.dir1 + d2 * plane.dir2;
    float distance = length(ray.position - closestPoint);

    return distance;
}

// Very simple function to get the distance to a square with a certain radius. 
float sdSphere(Ray ray, Sphere sphere) {
    return length(ray.position - sphere.position) - sphere.radius;
}

// Function to get the distance to the closest object 
// but also remember which object it is (stored in hitInfo). 
// Might be a lot of better ways to do this, but it works! 
float distanceToClosestObject(Ray ray, out HitInfo hitInfo) {   
    float minDist = 1000.0f; 
    int i = 0;
    for (i = 0; i < NUM_SPHERES; ++i) {
        float distance_to_sphere = sdSphere(ray, spheres[i]);
        if (minDist > distance_to_sphere){
            hitInfo.type = 0;
            hitInfo.index = i; 
            minDist = distance_to_sphere;
        }
    }

    for (i = 0; i < NUM_PLANES; ++i) {
        float distance_to_plane = sdPlane(ray, planes[i]);
        if (minDist > distance_to_plane) {
            hitInfo.type = 1;
            hitInfo.index = i; 
            minDist = distance_to_plane;
        }
    }

    for (i = 0; i < NUM_FRACTALS; ++i) {
        int iterations; 
        float distance_to_fractal = sdFractal(ray.position, iterations, fractals[i]);
        if (minDist > distance_to_fractal) {
            hitInfo.type = 2;
            hitInfo.index = i; 
            hitInfo.fractalIterations = iterations; 
            minDist = distance_to_fractal;
        }
    }

    return minDist;
}

// Fill in the rest of the information in HitInfo. 
void getObjectAttrib(inout HitInfo hitInfo)
{
    // The ray hit a sphere. 
    if (hitInfo.type == 0)
    {
        hitInfo.normal = normalize(hitInfo.position - spheres[hitInfo.index].position);
        hitInfo.color = spheres[hitInfo.index].color; 
        hitInfo.reflective = clamp(spheres[hitInfo.index].reflective, 0.0, 1.0); 
    }
    // The ray hit a plane. 
    else if (hitInfo.type == 1)
    {
        hitInfo.normal = normalize(cross(planes[hitInfo.index].dir1, planes[hitInfo.index].dir2));
        hitInfo.color = planes[hitInfo.index].color; 
        hitInfo.reflective = clamp(planes[hitInfo.index].reflective, 0.0, 1.0); 
    }
    // The ray hit a fractal. 
    else if (hitInfo.type == 2)
    {
         hitInfo.normal = getNormalMandel(hitInfo, fractals[hitInfo.index]); 
         float t = float(hitInfo.fractalIterations) / 15.0;
         hitInfo.color = mix(fractals[hitInfo.index].colorA, fractals[hitInfo.index].colorB, t);
         hitInfo.reflective = clamp(fractals[hitInfo.index].reflective, 0.0, 1.0); 
    }
}


// Ray marching loop, returns true if hit or false otherwise. 
// Information stored in HitInfo struct.  
// A lot of inspiration from: https://blog.maximeheckel.com/posts/painting-with-math-a-gentle-study-of-raymarching/
bool rayMarch(Ray ray, out HitInfo hitInfo, bool isShadowRay, out int marchSteps) {
    float totalDist = 0.0;
    int maxSteps = isShadowRay ? 100 : 150;

    // Decides how close the ray must be to the object. 
    const float minDist = 0.001;

    ray.origin = ray.position;

    for (int i = 0; i < maxSteps && totalDist < ray.maxDist; i++) {
        ray.position = ray.origin + totalDist * ray.direction;
        float distance = distanceToClosestObject(ray, hitInfo);
        marchSteps = i; 

        if (distance < minDist) {
            // Fill out the hitInfo with various information 
            // about the object that has been hit. 
            hitInfo.position = ray.position;
            hitInfo.dist = totalDist;
            getObjectAttrib(hitInfo);
            return true;
        }
            
        totalDist += distance;
    }

    return false;  // No hit
}

// This is an attempt to calculate the shadow with the help of rayMarching 
// Unfortunately it is very slow and makes my computer fly away. 
float calculateShadow(HitInfo hitInfo)
{
    float shadow = 1.0f; 
    for (int i = 0; i < NUM_LIGHTSOURCES; ++i) {
        Ray ray;
        ray.position = hitInfo.position + hitInfo.normal * 0.01;  
        ray.direction = normalize(ls[i].position - ray.position);
        ray.maxDist = length(ls[i].position - ray.position); 

        HitInfo hitInfoTemp;
        int a; 
        if (rayMarch(ray, hitInfoTemp, true, a)) 
            shadow -= 1.0 / float(NUM_LIGHTSOURCES); 
        
    }

    return clamp(shadow, 0.0, 1.0);
}

// Normal phong shading that is taken from assignment 1. 
float phongShading(HitInfo hitInfo)
{
    
    float diffuse = 0.0; 
    float specular = 0.0; 
    float attenuation = 0.0;

    // Ambient
    float ambient = 0.05f; 

    // Stuff 
    vec3 normalizedNormal = normalize(hitInfo.normal); 
    vec3 viewDirection = normalize(camPos - hitInfo.position); 

    for (int i = 0; i < NUM_LIGHTSOURCES; ++i) {

        // Attenuation. 
        float dist = length(ls[i].position - hitInfo.position);
        attenuation += 1/(0.2 + dist*0.02 + pow(dist, 2) * 0.04);
        
        vec3 lightDirection = normalize(ls[i].position - hitInfo.position);

        // Diffuse 
        diffuse += max(dot(normalizedNormal, lightDirection), 0.0);

        // Specular
        vec3 reflectionDirection = reflect(-lightDirection, normalizedNormal);
        float specAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0f), 32);
        specular += specAmount; 
    }
    
    
    return (diffuse + ambient) * attenuation + specular;   // * calculateShadow(hitInfo)
}

// This function really came from playing around with ray-marching. 
// In ray tracing one can do the same trick by reflecting the incomming ray 
// and trace the reflected ray and use whatever it hits as a reflection. 
// Very similiar to this video: https://www.youtube.com/watch?v=Qz0KTGYJtUk&t=1606s&ab_channel=SebastianLague (time 27.15)
void reflectionCalculation(Ray ray, HitInfo hitInfo, vec2 uv, out vec3 color)
{
    float reflectiveFactor = 1.0; 

    for(int i = 0; i < reflectionBounces && hitInfo.reflective > 0.01; ++i) {

        Ray reflRay; 
        reflRay.position = hitInfo.position + hitInfo.normal * 0.01; 
        reflRay.direction = reflect(normalize(ray.direction), normalize(hitInfo.normal));
        reflRay.maxDist = 100.0;

        HitInfo reflHit; 
        int marchSteps; 
        if (rayMarch(reflRay, reflHit, false, marchSteps)) {
            reflectiveFactor *= hitInfo.reflective;
            vec3 reflColor = reflHit.color * phongShading(reflHit); 
            color = mix(color, reflColor, reflectiveFactor) + dither(uv);

            hitInfo = reflHit; 
            ray = reflRay; 
        }  
    }
}

// To make the fractal pop a bit more. Shouldn't affect other things. 
float brightness(int marchSteps, HitInfo hitInfo)
{
    if (hitInfo.type == 2)
    {
        return (marchSteps / 40.0f); 
    }
    return 1.0; 
}

void main() {
    // In ray marching, we assume the camera is at the origin and looking down the -Z axis.
    // Therefore have to convert to -1 and 1. 
    // Source: https://michaelwalczyk.com/blog-ray-marching.html 
    vec2 uv = TexCoords * 2.0 - 1.0;  
    uv.x *= aspectRatio; 

    vec3 color = vec3(0.0);
    HitInfo hitInfo; 
    Ray ray; 
    ray.position = camPos;
    ray.direction = getRayDirection(uv); 
    ray.maxDist = 100.0;

    int marchSteps; 
    if(rayMarch(ray, hitInfo, false, marchSteps))
    {
        color = hitInfo.color * phongShading(hitInfo) * brightness(marchSteps, hitInfo) + dither(uv);

        if (reflectionBounces > 0) 
            reflectionCalculation(ray, hitInfo, uv, color);
    }
    FragColor = vec4(color, 1.0);
}